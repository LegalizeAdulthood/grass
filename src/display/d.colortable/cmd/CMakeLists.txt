add_executable(grass-d-colortable main.cpp)
target_link_libraries(grass-d-colortable PRIVATE grass-d grass-display grass-raster grass-gis)
target_include_directories(grass-d-colortable PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-colortable PROPERTIES
    OUTPUT_NAME d.colortable
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-colortable "Display")
