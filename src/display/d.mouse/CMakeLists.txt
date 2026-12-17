add_executable(grass-d-mouse main.cpp setup.cpp where.cpp)
target_link_libraries(grass-d-mouse PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-mouse PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-mouse PROPERTIES
    OUTPUT_NAME d.mouse
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-mouse "Display")
