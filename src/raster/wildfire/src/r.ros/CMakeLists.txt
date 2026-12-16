add_executable(grass-r-ros main.cpp spot_dist.cpp)
target_link_libraries(grass-r-ros PRIVATE grass-gis grass-linkm)
set_target_properties(grass-r-ros PROPERTIES
    OUTPUT_NAME r.ros
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-ros "Raster")
