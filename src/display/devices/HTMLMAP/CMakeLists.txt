add_executable(grass-monitor-htmlmap
    Can_do.cpp
    Color.cpp
    Draw_line.cpp
    Get_w_box.cpp
    Get_w_line.cpp
    Get_w_pnt.cpp
    Graph_Clse.cpp
    Graph_Set.cpp
    Panel.cpp
    Polygn_abs.cpp
    Reset_clr.cpp
    Text.cpp)
target_link_libraries(grass-monitor-htmlmap PRIVATE grass-monitor-driver)
set_target_properties(grass-monitor-htmlmap PROPERTIES OUTPUT_NAME HTMLMAP)
target_folder(grass-monitor-htmlmap "Display/Devices")
