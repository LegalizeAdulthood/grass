add_executable(grass-d-scale main.cpp draw_scale.cpp)
target_link_libraries(grass-d-scale PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-scale PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-scale PROPERTIES
    OUTPUT_NAME d.scale
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-scale "Display")
