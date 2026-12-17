find_package(PNG REQUIRED)

add_executable(grass-monitor-png
    Can_do.cpp
    Client.cpp
    Clr_table.cpp
    Color.cpp
    Draw_line.cpp
    Get_w_box.cpp
    Get_w_line.cpp
    Get_w_pnt.cpp
    Graph_Clse.cpp
    Graph_Set.cpp
    Panel.cpp
    Polygn_abs.cpp
    Raster_int.cpp
    Respond.cpp
    write.cpp)
target_link_libraries(grass-monitor-png PRIVATE grass-monitor-driver PNG::PNG)
set_target_properties(grass-monitor-png PROPERTIES
    OUTPUT_NAME PNG
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/driver$<0:>")
install(TARGETS grass-monitor-png RUNTIME DESTINATION driver COMPONENT gks-monitor)
target_folder(grass-monitor-png "Display/Devices")
