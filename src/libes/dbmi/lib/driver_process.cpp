#include <dbmi/driver_process.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <memory>

using DriverStream = std::unique_ptr<FILE, decltype(&std::fclose)>;

#if defined(HAVE_CREATEPROCESS)

#include <windows.h>
#include <fcntl.h>
#include <io.h>
#include <string>
#include <system_error>
#include <vector>

struct HandleCloser
{
    void operator()(HANDLE handle) const
    {
        CloseHandle(handle);
    }
};
using DriverHandle = std::unique_ptr<void, HandleCloser>;

static bool process_error(const char *operation, DWORD code)
{
    const std::string message = std::string(operation) + ": " +
                                std::system_category().message(static_cast<int>(code));
    db_error(message.c_str());
    return false;
}

static bool open_pipe(DriverHandle &read, DriverHandle &write, bool child_reads)
{
    SECURITY_ATTRIBUTES attributes = {sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
    HANDLE reader, writer;
    if (!CreatePipe(&reader, &writer, &attributes, 0))
        return process_error("cannot create database driver pipe", GetLastError());
    read.reset(reader);
    write.reset(writer);

    HANDLE parent = child_reads ? writer : reader;
    if (!SetHandleInformation(parent, HANDLE_FLAG_INHERIT, 0))
        return process_error("cannot set database pipe inheritance", GetLastError());
    return true;
}

static FILE *open_stream(DriverHandle &handle, int access, const char *mode)
{
    const int descriptor = _open_osfhandle(reinterpret_cast<std::intptr_t>(handle.get()),
                                         access | _O_BINARY | _O_NOINHERIT);
    if (descriptor == -1)
        return nullptr;
    handle.release();

    FILE *stream = _fdopen(descriptor, mode);
    if (!stream)
        _close(descriptor);
    return stream;
}

static HANDLE inherit_stderr()
{
    const HANDLE standard_error = GetStdHandle(STD_ERROR_HANDLE);
    HANDLE inherited;
    if (standard_error && standard_error != INVALID_HANDLE_VALUE &&
        DuplicateHandle(GetCurrentProcess(), standard_error, GetCurrentProcess(),
                        &inherited, 0, TRUE, DUPLICATE_SAME_ACCESS))
        return inherited;

    SECURITY_ATTRIBUTES attributes = {sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
    inherited = CreateFileA("NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                            &attributes, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    return inherited == INVALID_HANDLE_VALUE ? nullptr : inherited;
}

bool start_dbmi_process(DbmiProcess &process)
{
    DriverHandle child_input, parent_output, parent_input, child_output;
    if (!open_pipe(child_input, parent_output, true) ||
        !open_pipe(parent_input, child_output, false))
        return false;

    DriverStream send(open_stream(parent_output, _O_WRONLY, "wb"), std::fclose);
    DriverStream recv(open_stream(parent_input, _O_RDONLY, "rb"), std::fclose);
    if (!send || !recv)
    {
        db_syserror("cannot open database driver streams");
        return false;
    }

    DriverHandle child_error(inherit_stderr());
    if (!child_error)
        return process_error("cannot inherit database driver diagnostics", GetLastError());

    SIZE_T size = 0;
    InitializeProcThreadAttributeList(nullptr, 1, 0, &size);
    if (!size)
        return process_error("cannot size database driver handle list", GetLastError());
    std::vector<unsigned char> storage(size);
    STARTUPINFOEXA options = {};
    options.lpAttributeList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(storage.data());
    if (!InitializeProcThreadAttributeList(options.lpAttributeList, 1, 0, &size))
        return process_error("cannot initialize database driver handle list", GetLastError());

    options.StartupInfo.cb = sizeof options;
    options.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    options.StartupInfo.hStdInput = child_input.get();
    options.StartupInfo.hStdOutput = child_output.get();
    options.StartupInfo.hStdError = child_error.get();
    HANDLE inherited[] = {child_input.get(), child_output.get(), child_error.get()};
    if (!UpdateProcThreadAttribute(options.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                                   inherited, sizeof inherited, nullptr, nullptr))
    {
        const DWORD error = GetLastError();
        DeleteProcThreadAttributeList(options.lpAttributeList);
        return process_error("cannot restrict database driver handle inheritance", error);
    }

    const char *executable = process.driver.dbmscap.startup;
    std::string command = std::string("\"") + executable + "\"";
    PROCESS_INFORMATION child = {};
    const BOOL started = CreateProcessA(executable, command.data(), nullptr, nullptr, TRUE,
                                        EXTENDED_STARTUPINFO_PRESENT | CREATE_NO_WINDOW,
                                        nullptr, nullptr, &options.StartupInfo, &child);
    const DWORD error = started ? ERROR_SUCCESS : GetLastError();
    DeleteProcThreadAttributeList(options.lpAttributeList);
    if (!started)
        return process_error("cannot start database driver", error);

    CloseHandle(child.hThread);
    process.native_handle = child.hProcess;
    process.driver.pid = static_cast<int>(child.dwProcessId);
    process.driver.send = send.release();
    process.driver.recv = recv.release();
    return true;
}

int wait_dbmi_process(DbmiProcess &process)
{
    DriverHandle handle(static_cast<HANDLE>(process.native_handle));
    process.native_handle = nullptr;
    if (WaitForSingleObject(handle.get(), INFINITE) != WAIT_OBJECT_0)
        return -1;

    DWORD status;
    return GetExitCodeProcess(handle.get(), &status) ? static_cast<int>(status) : -1;
}

#elif defined(HAVE_FORK_PIPE_TRANSPORT)

#include <cerrno>
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>

static bool prepare_descriptor(int &descriptor)
{
    if (descriptor <= STDERR_FILENO)
    {
        const int duplicate = fcntl(descriptor, F_DUPFD, STDERR_FILENO + 1);
        if (duplicate < 0)
            return false;
        close(descriptor);
        descriptor = duplicate;
    }
    return fcntl(descriptor, F_SETFD, FD_CLOEXEC) != -1;
}

struct DriverPipe
{
    int descriptors[2] = {-1, -1};

    ~DriverPipe()
    {
        for (int descriptor : descriptors)
            if (descriptor != -1)
                close(descriptor);
    }

    bool open()
    {
        return pipe(descriptors) == 0 && prepare_descriptor(descriptors[0]) &&
               prepare_descriptor(descriptors[1]);
    }
};

static FILE *open_stream(int &descriptor, const char *mode)
{
    FILE *stream = fdopen(descriptor, mode);
    if (stream)
        descriptor = -1;
    return stream;
}

bool start_dbmi_process(DbmiProcess &process)
{
    DriverPipe input, output;
    if (!input.open() || !output.open())
    {
        db_syserror("cannot create database driver pipes");
        return false;
    }

    DriverStream send(open_stream(input.descriptors[1], "wb"), std::fclose);
    DriverStream recv(open_stream(output.descriptors[0], "rb"), std::fclose);
    if (!send || !recv)
    {
        db_syserror("cannot open database driver streams");
        return false;
    }

    /* CodeCenter can attach using the raw file descriptor arguments. */
    char *debugger = std::getenv("CODECENTER");
    const pid_t child = fork();
    if (child == -1)
    {
        db_syserror("cannot start database driver");
        return false;
    }
    if (child == 0)
    {
        if (debugger && *debugger)
        {
            if (fcntl(input.descriptors[0], F_SETFD, 0) != -1 &&
                fcntl(output.descriptors[1], F_SETFD, 0) != -1)
                execlp(debugger, debugger, "-p", "project.driver", static_cast<char *>(nullptr));
        }
        else if (dup2(input.descriptors[0], STDIN_FILENO) != -1 &&
                 dup2(output.descriptors[1], STDOUT_FILENO) != -1)
        {
            char *executable = process.driver.dbmscap.startup;
            char *arguments[] = {executable, nullptr};
            execv(executable, arguments);
        }
        _exit(127);
    }

    if (debugger && *debugger)
        std::fprintf(stderr, "Use <%d %d>\n", input.descriptors[0], output.descriptors[1]);
    process.driver.pid = child;
    process.driver.send = send.release();
    process.driver.recv = recv.release();
    return true;
}

int wait_dbmi_process(DbmiProcess &process)
{
    int status;
    pid_t waited;
    do
        waited = waitpid(process.driver.pid, &status, 0);
    while (waited == -1 && errno == EINTR);

    return waited == process.driver.pid ? status : -1;
}

#else

bool start_dbmi_process(DbmiProcess &)
{
    db_error("database driver process transport unavailable");
    return false;
}

int wait_dbmi_process(DbmiProcess &)
{
    return -1;
}

#endif
