include(GrassPlatformFeatures)

option(GRASS_USE_MONITOR_FIFO "Use FIFOs for legacy monitor connections" OFF)
if(GRASS_USE_MONITOR_FIFO)
    if(NOT HAVE_MKFIFO)
        message(FATAL_ERROR "Legacy FIFO monitor connections require mkfifo")
    endif()
elseif(HAVE_UNIX_DOMAIN_SOCKETS)
    set(USE_G_SOCKS ON)
elseif(HAVE_LOCAL_NAMED_PIPES)
    set(USE_MONITOR_NAMED_PIPES ON)
endif()

configure_file(
    "${PROJECT_SOURCE_DIR}/src/include/config.h.in"
    "${PROJECT_BINARY_DIR}/include/config.h")

configure_file("${PROJECT_SOURCE_DIR}/src/include/version.h.in" "${PROJECT_BINARY_DIR}/include/version.h" @ONLY)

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
add_subdirectory(scripts)
