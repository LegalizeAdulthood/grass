add_library(grass-monitor-dispatch OBJECT command.cpp pad.cpp)
target_include_directories(grass-monitor-dispatch PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-monitor-dispatch PRIVATE grass-gis)
target_folder(grass-monitor-dispatch "Display/Devices")

add_library(grass-monitor-driver STATIC
    Box_abs.cpp
    Box_rel.cpp
    Client.cpp
    Clr_table.cpp
    Color.cpp
    Cont_abs.cpp
    Cont_rel.cpp
    Erase.cpp
    Font_get.cpp
    Get_t_box.cpp
    Linemod.cpp
    Move_abs.cpp
    Move_rel.cpp
    Num_colors.cpp
    Plydts_abs.cpp
    Plydts_rel.cpp
    Plylne_abs.cpp
    Plylne_rel.cpp
    Polygn_rel.cpp
    Raster_int.cpp
    Raster_chr.cpp
    Raster_def.cpp
    Reset_clrs.cpp
    Respond.cpp
    Returns.cpp
    Set_window.cpp
    Standard_color.cpp
    Text.cpp
    Text_size.cpp
    Work.cpp
    clip.cpp
    color_supp.cpp
    font.cpp
    monitor_session.cpp
    utils.cpp
    RGB.cpp
    Text2.cpp)
if(USE_MONITOR_NAMED_PIPES)
    target_sources(grass-monitor-driver PRIVATE main_windows.cpp)
    target_include_directories(grass-monitor-driver PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/raster")
    target_link_libraries(grass-monitor-driver PRIVATE grass-raster)
else()
    target_sources(grass-monitor-driver PRIVATE main.cpp monitor_connection.cpp)
    if(USE_G_SOCKS)
        target_sources(grass-monitor-driver PRIVATE connect_sock.cpp)
    else()
        target_sources(grass-monitor-driver PRIVATE connect_fifo.cpp)
    endif()
endif()
target_include_directories(grass-monitor-driver
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" "${PROJECT_BINARY_DIR}/include"
    PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-monitor-driver PUBLIC grass-gis PRIVATE grass-monitor-dispatch)
target_folder(grass-monitor-driver "Display/Devices")
