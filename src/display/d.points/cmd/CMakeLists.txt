add_executable(grass-d-points main.cpp draw.cpp setup.cpp)
target_link_libraries(grass-d-points PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-points PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-points PROPERTIES
    OUTPUT_NAME d.points
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-points "Display")

grass_install_commands(display-geometry grass-d-points)
