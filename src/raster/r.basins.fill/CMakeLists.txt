add_executable(grass-r-basins-fill main.cpp read_map.cpp die.cpp)
target_link_libraries(grass-r-basins-fill PRIVATE grass-gis)
set_target_properties(grass-r-basins-fill PROPERTIES
    OUTPUT_NAME r.basins.fill
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-basins-fill "Raster")
