include(CheckIncludeFile)
include(CheckSymbolExists)
include(CheckCXXSourceCompiles)
include(CheckCXXSymbolExists)


check_include_file(io.h HAVE_IO_H)
check_symbol_exists(_setmode "io.h;fcntl.h" HAVE_SETMODE)
check_include_file(unistd.h HAVE_UNISTD_H)
check_symbol_exists(_getpid "process.h" HAVE_GETPID_CRT)
check_symbol_exists(getpid "unistd.h" HAVE_GETPID)
check_symbol_exists(gethostname "unistd.h" HAVE_GETHOSTNAME)
check_symbol_exists(uname "sys/utsname.h" HAVE_UNAME)

if(HAVE_UNISTD_H)
    check_cxx_source_compiles([=[
        #include <sys/stat.h>
        #include <unistd.h>

        int main()
        {
            struct stat info = {};
            return info.st_uid == getuid() && info.st_uid == geteuid();
        }
    ]=] HAVE_STAT_UID)

    check_cxx_source_compiles([=[
        #include <signal.h>
        #include <unistd.h>

        int main()
        {
            return kill(getpid(), SIGTSTP);
        }
    ]=] HAVE_TERMINAL_JOB_CONTROL)
endif()


check_cxx_symbol_exists(tcgetattr termios.h HAVE_TCGETATTR)
check_cxx_symbol_exists(sigaction signal.h HAVE_SIGACTION)
check_cxx_symbol_exists(
    GetConsoleScreenBufferInfo windows.h HAVE_CONSOLE_SCREEN_BUFFER)
check_cxx_symbol_exists(fork unistd.h HAVE_FORK)
check_cxx_symbol_exists(setpgid unistd.h HAVE_SETPGID)
if(HAVE_FORK AND HAVE_SETPGID)
    set(HAVE_FORK_AND_SETPGID ON)
endif()

check_cxx_symbol_exists(execl unistd.h HAVE_EXECL)
check_cxx_symbol_exists(waitpid "sys/types.h;sys/wait.h" HAVE_WAITPID)
if(HAVE_FORK AND HAVE_EXECL AND HAVE_WAITPID)
    set(HAVE_FORK_EXECL_WAIT ON)
endif()
check_cxx_symbol_exists(popen stdio.h HAVE_POPEN)
check_cxx_symbol_exists(pclose stdio.h HAVE_PCLOSE)
check_cxx_symbol_exists(_popen stdio.h HAVE_POPEN_CRT)
check_cxx_symbol_exists(_pclose stdio.h HAVE_PCLOSE_CRT)
if(HAVE_POPEN AND HAVE_PCLOSE)
    set(HAVE_POSIX_POPEN ON)
elseif(HAVE_POPEN_CRT AND HAVE_PCLOSE_CRT)
    set(HAVE_CRT_POPEN ON)
else()
    message(FATAL_ERROR "Shared GIS process pipes require popen and pclose")
endif()

# Exercise the POSIX endpoint and the declarations the monitor uses.
check_cxx_source_compiles([=[
    #include <sys/socket.h>
    #include <sys/un.h>
    #include <unistd.h>

    int main()
    {
        sockaddr_un address{};
        address.sun_family = AF_UNIX;
        const int endpoint = socket(AF_UNIX, SOCK_STREAM, 0);
        const int result = connect(endpoint, reinterpret_cast<sockaddr *>(&address),
                                   sizeof(address));
        close(endpoint);
        return result;
    }
]=] HAVE_POSIX_LOCAL_SOCKET_API)
set(HAVE_UNIX_DOMAIN_SOCKETS ${HAVE_POSIX_LOCAL_SOCKET_API})
check_cxx_symbol_exists(mkfifo "sys/stat.h" HAVE_MKFIFO)

include(CMakePushCheckState)
cmake_push_check_state(RESET)
set(CMAKE_REQUIRED_LIBRARIES advapi32)
check_cxx_source_compiles([=[
    #include <windows.h>
    #include <sddl.h>
    #include <io.h>
    #include <fcntl.h>

    int main()
    {
        LPWSTR identifier = nullptr;
        ConvertSidToStringSidW(nullptr, &identifier);
        HANDLE pipe = CreateNamedPipeW(L"", PIPE_ACCESS_DUPLEX,
            PIPE_TYPE_BYTE | PIPE_REJECT_REMOTE_CLIENTS, 1, 0, 0, 0, nullptr);
        return _open_osfhandle(reinterpret_cast<intptr_t>(pipe), _O_BINARY);
    }
]=] HAVE_LOCAL_NAMED_PIPES)
cmake_pop_check_state()
