add_executable(grass-r-rescale-eq main.cpp get_range.cpp get_stats.cpp)
target_link_libraries(grass-r-rescale-eq PRIVATE grass-r-reclass-rules grass-gis)
set_target_properties(grass-r-rescale-eq PROPERTIES
    OUTPUT_NAME r.rescale.eq
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-rescale-eq "Raster")
