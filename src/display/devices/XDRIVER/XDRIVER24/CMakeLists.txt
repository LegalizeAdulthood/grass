find_package(X11 REQUIRED)
configure_file(
    "${PROJECT_SOURCE_DIR}/src/include/winname.h.in"
    "${PROJECT_BINARY_DIR}/include/winname.h"
    @ONLY)

add_executable(grass-monitor-xdriver
    Box_abs.cpp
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
    Plylne_abs.cpp
    Polygn_abs.cpp
    Raster.cpp
    Raster_RGB.cpp
    Respond.cpp
    Serve_Xevent.cpp
    Work.cpp
    alloc.cpp)
target_link_libraries(grass-monitor-xdriver PRIVATE grass-monitor-driver X11::X11)
set_target_properties(grass-monitor-xdriver PROPERTIES
    OUTPUT_NAME XDRIVER
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/driver$<0:>")
target_folder(grass-monitor-xdriver "Display/Devices")

grass_install_runtime(driver legacy-x11-monitor grass-monitor-xdriver)
