include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-mode main.cpp read_stats.cpp write_rec.cpp)
target_process_features(grass-r-mode)
target_link_libraries(grass-r-mode PRIVATE grass-r-reclass-rules grass-gis)
add_dependencies(grass-r-mode grass-r-stats)
set_target_properties(grass-r-mode PROPERTIES
    OUTPUT_NAME r.mode
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-mode "Raster")
