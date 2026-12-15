add_executable(grass-r-stats main.cpp raw_stats.cpp cell_stats.cpp stats.cpp)
target_include_directories(grass-r-stats PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-stats PRIVATE grass-gis)
set_target_properties(grass-r-stats PROPERTIES
    OUTPUT_NAME r.stats
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-stats "Raster")
