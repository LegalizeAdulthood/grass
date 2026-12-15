add_executable(grass-r-in-arc main.cpp gethead.cpp)
target_link_libraries(grass-r-in-arc PRIVATE grass-gis)
set_target_properties(grass-r-in-arc PROPERTIES
    OUTPUT_NAME r.in.arc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-arc "Raster")
