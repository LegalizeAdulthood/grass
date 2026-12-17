add_executable(grass-d-font main.cpp)
target_link_libraries(grass-d-font PRIVATE grass-display grass-raster grass-d grass-gis)
target_include_directories(grass-d-font PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-font PROPERTIES
    OUTPUT_NAME d.font
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-font "Display")
