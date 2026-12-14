include(CheckIncludeFile)
include(CheckCXXSourceCompiles)

check_include_file(io.h HAVE_IO_H)
check_include_file(unistd.h HAVE_UNISTD_H)

if(HAVE_IO_H)
    check_cxx_source_compiles([=[
        #include <fcntl.h>
        #include <io.h>
        #include <stdio.h>
        #include <sys/types.h>

        int main()
        {
            char buffer;
            _off_t offset = 0;
            _setmode(0, _O_BINARY);
            _read(0, &buffer, 1);
            _write(0, &buffer, 1);
            return _lseeki64(0, offset, SEEK_SET) == -1;
        }
    ]=] HAVE_IO_H_FILE_FUNCTIONS)
    set(segment_file_io_available "${HAVE_IO_H_FILE_FUNCTIONS}")
elseif(HAVE_UNISTD_H)
    check_cxx_source_compiles([=[
        #include <stdio.h>
        #include <sys/types.h>
        #include <unistd.h>

        int main()
        {
            char buffer;
            off_t offset = 0;
            read(0, &buffer, 1);
            write(0, &buffer, 1);
            return lseek(0, offset, SEEK_SET) == -1;
        }
    ]=] HAVE_UNISTD_H_FILE_FUNCTIONS)
    set(segment_file_io_available "${HAVE_UNISTD_H_FILE_FUNCTIONS}")
endif()

if(NOT segment_file_io_available)
    message(FATAL_ERROR "The segment library requires descriptor read, write, and seek functions")
endif()

configure_file(
    "${PROJECT_SOURCE_DIR}/src/include/config.h.in"
    "${PROJECT_BINARY_DIR}/include/config.h")

add_library(grass-segment STATIC
    address.cpp
    flush.cpp
    format.cpp
    get.cpp
    get_row.cpp
    init.cpp
    pagein.cpp
    pageout.cpp
    put.cpp
    put_row.cpp
    release.cpp
    seek.cpp
    setup.cpp)
target_include_directories(grass-segment PUBLIC "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-segment PUBLIC grass-gis)
target_folder(grass-segment "Libraries")
