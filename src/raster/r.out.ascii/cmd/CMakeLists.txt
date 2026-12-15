add_executable(grass-r-out-ascii main.cpp formspecific.cpp)
target_link_libraries(grass-r-out-ascii PRIVATE grass-gis)
set_target_properties(grass-r-out-ascii PROPERTIES
    OUTPUT_NAME r.out.ascii
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-ascii "Raster")
