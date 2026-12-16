add_executable(grass-r-surf-area main.cpp)
target_link_libraries(grass-r-surf-area PRIVATE grass-gis)
set_target_properties(grass-r-surf-area PROPERTIES
    OUTPUT_NAME r.surf.area
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-surf-area "Raster")
