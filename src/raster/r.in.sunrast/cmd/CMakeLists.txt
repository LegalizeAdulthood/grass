add_executable(grass-r-in-sunrast main.cpp)
target_link_libraries(grass-r-in-sunrast PRIVATE grass-gis)
set_target_properties(grass-r-in-sunrast PROPERTIES
    OUTPUT_NAME r.in.sunrast
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-sunrast "Raster")
