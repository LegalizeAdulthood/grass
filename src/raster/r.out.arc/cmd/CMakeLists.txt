add_executable(grass-r-out-arc main.cpp)
target_link_libraries(grass-r-out-arc PRIVATE grass-gis)
set_target_properties(grass-r-out-arc PROPERTIES
    OUTPUT_NAME r.out.arc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-arc "Raster")
