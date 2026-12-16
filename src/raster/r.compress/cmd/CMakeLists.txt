add_executable(grass-r-compress main.cpp)
target_link_libraries(grass-r-compress PRIVATE grass-r-compress-common)
set_target_properties(grass-r-compress PROPERTIES
    OUTPUT_NAME r.compress
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-compress "Raster")
