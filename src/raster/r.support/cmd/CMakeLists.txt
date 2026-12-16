add_executable(grass-r-support support.cpp)
target_link_libraries(grass-r-support PRIVATE grass-r-support-histogram)
set_target_properties(grass-r-support PROPERTIES
    OUTPUT_NAME r.support
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-support "Raster")
