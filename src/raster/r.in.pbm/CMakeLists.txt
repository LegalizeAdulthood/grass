add_executable(grass-r-in-pbm r.in.pbm.cpp)
target_link_libraries(grass-r-in-pbm PRIVATE grass-gis)
set_target_properties(grass-r-in-pbm PROPERTIES
    OUTPUT_NAME r.in.pbm
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-pbm "Raster")
