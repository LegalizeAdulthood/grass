add_executable(grass-d-sites main.cpp draw_point.cpp)
target_link_libraries(grass-d-sites PRIVATE grass-display grass-raster grass-dlg grass-datetime grass-gis)
target_include_directories(grass-d-sites PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-sites PROPERTIES
    OUTPUT_NAME d.sites
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-sites "Display")

grass_install_commands(display-sites grass-d-sites)
