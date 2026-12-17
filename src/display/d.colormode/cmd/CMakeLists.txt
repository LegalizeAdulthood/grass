add_executable(grass-d-colormode main.cpp)
target_link_libraries(grass-d-colormode PRIVATE grass-d grass-display grass-raster grass-gis)
target_include_directories(grass-d-colormode PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-colormode PROPERTIES
    OUTPUT_NAME d.colormode
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-colormode "Display")
