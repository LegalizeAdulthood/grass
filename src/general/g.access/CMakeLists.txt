include(CheckCXXSourceCompiles)
check_cxx_source_compiles([=[
    #include <sys/stat.h>
    #include <unistd.h>
    int main()
    {
        struct stat info = {};
        return stat(".", &info) || chmod(".", info.st_mode & (S_IRWXU | S_IRWXG | S_IRWXO));
    }
]=] HAVE_MAPSET_MODE_PERMISSIONS)
if(HAVE_MAPSET_MODE_PERMISSIONS)
    add_subdirectory(inter)
endif()
