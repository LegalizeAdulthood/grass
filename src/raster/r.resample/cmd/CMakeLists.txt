add_executable(grass-r-resample main.cpp)
target_link_libraries(grass-r-resample PRIVATE grass-gis)
set_target_properties(grass-r-resample PROPERTIES
    OUTPUT_NAME r.resample
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-resample "Raster")
