add_executable(grass-d-rast-arrow arrow.cpp)
target_link_libraries(grass-d-rast-arrow PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-rast-arrow PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-rast-arrow PROPERTIES
    OUTPUT_NAME d.rast.arrow
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-rast-arrow "Display")
