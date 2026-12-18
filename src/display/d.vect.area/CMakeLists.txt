add_executable(grass-d-vect-area d.vect.area.cpp)
target_link_libraries(grass-d-vect-area PRIVATE grass-display-vector-style grass-display grass-raster grass-vect32 grass-dig-atts grass-gis)
target_include_directories(grass-d-vect-area PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-vect-area PROPERTIES
    OUTPUT_NAME d.vect.area
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-vect-area "Display")

grass_install_commands(display-geometry grass-d-vect-area)
