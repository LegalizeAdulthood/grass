add_executable(grass-r-timestamp main.cpp)
target_link_libraries(grass-r-timestamp PRIVATE grass-gis)
set_target_properties(grass-r-timestamp PROPERTIES
    OUTPUT_NAME r.timestamp
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-timestamp "Raster")
