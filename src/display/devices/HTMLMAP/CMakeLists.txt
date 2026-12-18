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
set_target_properties(grass-monitor-htmlmap PROPERTIES
    OUTPUT_NAME HTMLMAP
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/driver$<0:>")
grass_install_runtime(driver gks-monitor grass-monitor-htmlmap)
target_folder(grass-monitor-htmlmap "Display/Devices")
