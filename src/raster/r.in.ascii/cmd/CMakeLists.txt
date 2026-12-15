add_executable(grass-r-in-ascii main.cpp gethead.cpp)
target_link_libraries(grass-r-in-ascii PRIVATE grass-gis)
set_target_properties(grass-r-in-ascii PROPERTIES
    OUTPUT_NAME r.in.ascii
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-ascii "Raster")
