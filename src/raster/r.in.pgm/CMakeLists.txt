add_executable(grass-r-in-pgm r.in.pgm.cpp)
target_link_libraries(grass-r-in-pgm PRIVATE grass-gis)
set_target_properties(grass-r-in-pgm PROPERTIES
    OUTPUT_NAME r.in.pgm
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-pgm "Raster")
