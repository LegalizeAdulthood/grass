include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-median main.cpp median.cpp read_stats.cpp write_rec.cpp)
target_process_features(grass-r-median)
target_link_libraries(grass-r-median PRIVATE grass-r-reclass-rules grass-gis)
add_dependencies(grass-r-median grass-r-stats)
set_target_properties(grass-r-median PROPERTIES
    OUTPUT_NAME r.median
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-median "Raster")
