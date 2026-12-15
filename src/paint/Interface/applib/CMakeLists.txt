include(CheckCXXSymbolExists)
check_cxx_symbol_exists(fork unistd.h HAVE_FORK)
check_cxx_symbol_exists(pipe unistd.h HAVE_PIPE)
check_cxx_symbol_exists(waitpid sys/wait.h HAVE_WAITPID)

if(HAVE_FORK AND HAVE_PIPE AND HAVE_WAITPID)
    add_library(grass-paint-applib STATIC
        alpha.cpp
        close.cpp
        colorlevel.cpp
        colormult.cpp
        colornum.cpp
        colortable.cpp
        colorvalue.cpp
        connect.cpp
        data.cpp
        device.cpp
        flush.cpp
        hres.cpp
        io.cpp
        lock.cpp
        misc.cpp
        nchars.cpp
        ncolors.cpp
        npixels.cpp
        open.cpp
        painter.cpp
        pictsize.cpp
        raster.cpp
        rle.cpp
        text.cpp
        vres.cpp)
    target_include_directories(grass-paint-applib
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/private" "${CMAKE_CURRENT_SOURCE_DIR}/.."
        PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
    target_link_libraries(grass-paint-applib PRIVATE grass-gis)
    target_folder(grass-paint-applib "Paint")
endif()
