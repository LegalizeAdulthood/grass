#include "session.h"

#include <cstdio>
#include <cstdlib>
#include <random>
#include <stdexcept>
#include <system_error>

#include <windows.h>

#include "process_argument.h"

namespace {

class Handle {
public:
    explicit Handle(HANDLE handle) : handle_(handle) {}
    Handle(const Handle &) = delete;
    Handle &operator=(const Handle &) = delete;

    ~Handle()
    {
        if (handle_)
            CloseHandle(handle_);
    }

    HANDLE get() const { return handle_; }

private:
    HANDLE handle_;
};

[[noreturn]] void fail(const char *operation, DWORD error = GetLastError())
{
    throw std::system_error(static_cast<int>(error), std::system_category(), operation);
}

HANDLE cancel_event = nullptr;

BOOL WINAPI on_console_control(DWORD event)
{
    if (event != CTRL_C_EVENT && event != CTRL_BREAK_EVENT)
        return FALSE;
    SetEvent(cancel_event);
    return TRUE;
}

class ConsoleControl {
public:
    explicit ConsoleControl(HANDLE event)
    {
        cancel_event = event;
        if (!SetConsoleCtrlHandler(on_console_control, TRUE))
            fail("SetConsoleCtrlHandler");
    }

    ConsoleControl(const ConsoleControl &) = delete;
    ConsoleControl &operator=(const ConsoleControl &) = delete;

    ~ConsoleControl()
    {
        SetConsoleCtrlHandler(on_console_control, FALSE);
    }
};

std::string find_program(std::string name)
{
    std::vector<char> path(32768);
    const DWORD capacity = static_cast<DWORD>(path.size());
    DWORD length = SearchPathA(nullptr, name.c_str(), nullptr, capacity, path.data(), nullptr);
    if (length == 0) {
        name += ".exe";
        length = SearchPathA(nullptr, name.c_str(), nullptr, capacity, path.data(), nullptr);
    }
    return length > 0 && length < capacity ? std::string(path.data(), length) : "";
}

} // namespace

std::filesystem::path session_base()
{
    std::vector<wchar_t> path(32768);
    const DWORD length = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
    if (length == 0 || length >= path.size())
        fail("GetModuleFileName");
    return std::filesystem::path(path.data()).parent_path().parent_path();
}

std::filesystem::path create_session_directory()
{
    const std::filesystem::path temp = std::filesystem::temp_directory_path();
    std::random_device random;
    for (int attempt = 0; attempt < 32; ++attempt) {
        const std::filesystem::path path = temp /
            ("grass-" + session_pid() + "-" + std::to_string(random()));
        if (std::filesystem::create_directory(path))
            return path;
    }
    throw std::runtime_error("Unable to create a private session directory");
}

void session_setenv(const char *name, const std::string &value)
{
    const int result = _putenv_s(name, value.c_str());
    if (result)
        throw std::system_error(result, std::generic_category(), name);
}

std::string session_pid()
{
    return std::to_string(GetCurrentProcessId());
}

std::string session_shell()
{
    const char *shell = std::getenv("ComSpec");
    return shell && *shell ? shell : "cmd.exe";
}

char session_path_separator()
{
    return ';';
}

int session_run(const std::vector<std::string> &arguments, bool interactive)
{
    const std::string program = find_program(arguments.front());
    if (program.empty()) {
        std::fprintf(stderr, "GRASS: Cannot find command: %s\n", arguments.front().c_str());
        return 127;
    }
    std::string command = process_argument(program.c_str());
    for (std::size_t index = 1; index < arguments.size(); ++index) {
        const std::string &argument = arguments[index];
        command += ' ';
        if (argument.empty() || argument.find_first_of(" \t\"") != std::string::npos)
            command += process_argument(argument.c_str());
        else
            command += argument;
    }

    const Handle job(CreateJobObjectW(nullptr, nullptr));
    if (!job.get())
        fail("CreateJobObject");
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
    limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (!SetInformationJobObject(job.get(), JobObjectExtendedLimitInformation,
                                 &limits, sizeof(limits)))
        fail("SetInformationJobObject");

    const Handle event(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    if (!event.get())
        fail("CreateEvent");
    const ConsoleControl control(event.get());

    STARTUPINFOA startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION info{};
    DWORD flags = CREATE_SUSPENDED;
    if (!interactive)
        flags |= CREATE_NEW_PROCESS_GROUP;
    if (!CreateProcessA(program.c_str(), command.data(), nullptr, nullptr, TRUE,
                        flags, nullptr, nullptr, &startup, &info))
        fail("CreateProcess");
    const Handle process(info.hProcess);
    const Handle thread(info.hThread);
    if (!AssignProcessToJobObject(job.get(), process.get())) {
        const DWORD error = GetLastError();
        TerminateProcess(process.get(), 126);
        fail("AssignProcessToJobObject", error);
    }
    if (ResumeThread(thread.get()) == static_cast<DWORD>(-1))
        fail("ResumeThread");

    const HANDLE handles[] = {process.get(), event.get()};
    const DWORD completed = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
    if (completed == WAIT_OBJECT_0 + 1) {
        TerminateJobObject(job.get(), 130);
        WaitForSingleObject(process.get(), INFINITE);
        return 130;
    }
    if (completed != WAIT_OBJECT_0)
        fail("WaitForMultipleObjects");
    DWORD status = 0;
    if (!GetExitCodeProcess(process.get(), &status))
        fail("GetExitCodeProcess");
    return static_cast<int>(status);
}
