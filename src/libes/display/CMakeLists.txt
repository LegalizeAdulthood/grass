add_library(grass-display STATIC
    get_win.cpp
    color_list.cpp
    clip.cpp
    cnversions.cpp
    draw.cpp
    ident_win.cpp
    list.cpp
    popup.cpp
    raster.cpp
    raster2.cpp
    raster_rgb.cpp
    scan_dbl.cpp
    scan_float.cpp
    scan_int.cpp
    setup.cpp
    tran_colr.cpp
    window.cpp)
target_include_directories(grass-display
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/private")
target_link_libraries(grass-display PRIVATE grass-raster grass-gis)
target_folder(grass-display "Libraries")

if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO OR USE_MONITOR_NAMED_PIPES)
    install(TARGETS grass-display ARCHIVE DESTINATION lib COMPONENT monitor-client)
    install(FILES "${PROJECT_SOURCE_DIR}/src/include/display.h"
        DESTINATION include COMPONENT monitor-client)
endif()
