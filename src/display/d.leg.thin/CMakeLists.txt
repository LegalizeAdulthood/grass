add_executable(grass-d-legend main.cpp box.cpp)
target_link_libraries(grass-d-legend PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-legend PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-legend PROPERTIES
    OUTPUT_NAME d.legend
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-legend "Display")
