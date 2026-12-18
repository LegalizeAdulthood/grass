add_executable(grass-d-icons main.cpp plot_points.cpp draw_icon.cpp setup.cpp)
target_link_libraries(grass-d-icons PRIVATE grass-display grass-raster grass-icon grass-gis)
target_include_directories(grass-d-icons PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-icons PROPERTIES
    OUTPUT_NAME d.icons
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-icons "Display")

grass_install_commands(display-sites grass-d-icons)
