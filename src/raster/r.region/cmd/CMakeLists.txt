add_executable(grass-r-region main.cpp)
target_link_libraries(grass-r-region PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-r-region PROPERTIES
    OUTPUT_NAME r.region
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-region "Raster")
