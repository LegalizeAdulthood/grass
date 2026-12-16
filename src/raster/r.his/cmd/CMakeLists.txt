add_executable(grass-r-his main.cpp his.cpp)
target_link_libraries(grass-r-his PRIVATE grass-gis)
set_target_properties(grass-r-his PROPERTIES
    OUTPUT_NAME r.his
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-his "Raster")
