include(CheckIncludeFile)
include(CheckCXXSourceCompiles)

check_include_file(io.h HAVE_IO_H)
check_include_file(unistd.h HAVE_UNISTD_H)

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

configure_file(
    "${PROJECT_SOURCE_DIR}/src/include/config.h.in"
    "${PROJECT_BINARY_DIR}/include/config.h")

add_subdirectory(libes)
