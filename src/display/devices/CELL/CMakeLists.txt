add_executable(grass-monitor-cell
    bresline.cpp
    file_io.cpp
    polyfill.cpp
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
    Reset_clr.cpp)
target_link_libraries(grass-monitor-cell PRIVATE grass-monitor-driver)
set_target_properties(grass-monitor-cell PROPERTIES
    OUTPUT_NAME CELL
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/driver$<0:>")
install(TARGETS grass-monitor-cell RUNTIME DESTINATION driver COMPONENT gks-monitor)
target_folder(grass-monitor-cell "Display/Devices")
