add_executable(grass-d-grid main.cpp plot.cpp plotborder.cpp)
target_link_libraries(grass-d-grid PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-grid PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-grid PROPERTIES
    OUTPUT_NAME d.grid
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-grid "Display")
