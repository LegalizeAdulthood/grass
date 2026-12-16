add_executable(grass-r-circle dist.cpp)
target_link_libraries(grass-r-circle PRIVATE grass-gis)
set_target_properties(grass-r-circle PROPERTIES
    OUTPUT_NAME r.circle
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-circle "Raster")
