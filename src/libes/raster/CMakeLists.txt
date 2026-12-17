add_library(grass-raster STATIC
    Box.cpp
    Color.cpp
    Clr_table.cpp
    Cont_abs.cpp
    Cont_rel.cpp
    Erase.cpp
    Flush.cpp
    Font.cpp
    Get_ncolors.cpp
    Get_t_box.cpp
    Get_w_box.cpp
    Get_w_line.cpp
    Get_w_pnt.cpp
    Move_abs.cpp
    Move_rel.cpp
    Panel.cpp
    Plydts_abs.cpp
    Plydts_rel.cpp
    Plylne_abs.cpp
    Plylne_rel.cpp
    Polygn_abs.cpp
    Polygn_rel.cpp
    RGB_color.cpp
    RGB_ras.cpp
    Raster.cpp
    Reset_clr.cpp
    Reset_clrs.cpp
    Returns.cpp
    Set_win.cpp
    Text.cpp
    Text_rot.cpp
    Text_size.cpp
    item_appnd.cpp
    item_del.cpp
    item_get.cpp
    item_list.cpp
    item_set.cpp
    lists.cpp
    pad_create.cpp
    pad_cur.cpp
    pad_delete.cpp
    pad_invent.cpp
    pad_list.cpp
    pad_select.cpp
    parse_mon.cpp
    perror.cpp)
if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO OR USE_MONITOR_NAMED_PIPES)
    target_sources(grass-raster PRIVATE io.cpp)
    install(TARGETS grass-raster ARCHIVE DESTINATION lib COMPONENT monitor-client)
    install(FILES
        "${PROJECT_SOURCE_DIR}/src/include/raster.h"
        "${PROJECT_SOURCE_DIR}/src/include/monitors.h"
        DESTINATION include COMPONENT monitor-client)
endif()
if(USE_MONITOR_NAMED_PIPES)
    target_sources(grass-raster PRIVATE monitor_pipe.cpp)
    target_link_libraries(grass-raster PRIVATE advapi32)
endif()
target_include_directories(grass-raster
    PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_compile_definitions(grass-raster PRIVATE USE_NLS=0)
target_include_directories(grass-raster
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include"
    PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-raster PRIVATE grass-gis)
target_folder(grass-raster "Libraries")
