add_executable(grass-r-info main.cpp)
target_link_libraries(grass-r-info PRIVATE grass-r-info-report)
set_target_properties(grass-r-info PROPERTIES
    OUTPUT_NAME r.info
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-info "Raster")
