add_executable(grass-d-measure main.cpp msurements.cpp draw_line.cpp)
target_link_libraries(grass-d-measure PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-measure PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-measure PROPERTIES
    OUTPUT_NAME d.measure
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-measure "Display")
