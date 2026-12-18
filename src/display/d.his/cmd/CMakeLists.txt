add_executable(grass-d-his main.cpp his.cpp)
target_link_libraries(grass-d-his PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-his PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-his PROPERTIES
    OUTPUT_NAME d.his
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-his "Display")

grass_install_commands(display-composite grass-d-his)
