add_executable(grass-r-volume main.cpp centroids.cpp)
target_link_libraries(grass-r-volume PRIVATE grass-gis)
set_target_properties(grass-r-volume PROPERTIES
    OUTPUT_NAME r.volume
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-volume "Raster")
