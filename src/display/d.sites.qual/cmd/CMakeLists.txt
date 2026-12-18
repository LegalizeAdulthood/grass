add_executable(grass-d-sites-qual main.cpp draw_point.cpp qualify.cpp)
target_link_libraries(grass-d-sites-qual PRIVATE grass-display grass-raster grass-dlg grass-datetime grass-gis)
target_include_directories(grass-d-sites-qual PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-sites-qual PROPERTIES
    OUTPUT_NAME d.sites.qual
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-sites-qual "Display")

grass_install_commands(display-sites grass-d-sites-qual)
