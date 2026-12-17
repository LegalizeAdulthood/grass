add_subdirectory(pgms)

if(USE_MONITOR_NAMED_PIPES OR ((USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO) AND HAVE_FORK))
    add_library(grass-monitor-process STATIC process.cpp)
    target_include_directories(grass-monitor-process
        PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}"
        PRIVATE "${PROJECT_BINARY_DIR}/include" "${PROJECT_SOURCE_DIR}/src/general/private")
    target_folder(grass-monitor-process "Display/Monitor")
endif()

if(USE_MONITOR_NAMED_PIPES)
    add_subdirectory(cmd)
elseif(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    include(CheckCXXSymbolExists)
    check_cxx_symbol_exists(fork unistd.h HAVE_FORK)
    if(HAVE_FORK)
        add_subdirectory(cmd)
        add_subdirectory(inter)
    endif()
endif()
