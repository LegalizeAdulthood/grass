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

option(GRASS_USE_MONITOR_FIFO "Use FIFOs for legacy monitor connections" OFF)
check_cxx_symbol_exists(AF_UNIX "sys/socket.h;sys/un.h" HAVE_UNIX_DOMAIN_SOCKETS)
check_cxx_symbol_exists(mkfifo "sys/stat.h" HAVE_MKFIFO)
if(GRASS_USE_MONITOR_FIFO)
    if(NOT HAVE_MKFIFO)
        message(FATAL_ERROR "Legacy FIFO monitor connections require mkfifo")
    endif()
elseif(HAVE_UNIX_DOMAIN_SOCKETS)
    set(USE_G_SOCKS ON)
endif()

configure_file(
    "${PROJECT_SOURCE_DIR}/src/include/config.h.in"
    "${PROJECT_BINARY_DIR}/include/config.h")

add_subdirectory(libes)
add_subdirectory(display)
add_subdirectory(general)
add_subdirectory(fonts)
add_subdirectory(paint)
add_subdirectory(raster)
add_subdirectory(mapdev)
add_subdirectory(sites)
add_subdirectory(imagery)
add_subdirectory(ps.map)
add_subdirectory(misc)
add_subdirectory(front.end)
