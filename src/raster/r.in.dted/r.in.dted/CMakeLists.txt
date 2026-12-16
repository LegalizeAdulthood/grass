add_executable(grass-r-in-dted main.cpp dted_read.cpp read_write.cpp)
target_link_libraries(grass-r-in-dted PRIVATE grass-gis)
set_target_properties(grass-r-in-dted PROPERTIES
    OUTPUT_NAME r.in.dted
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-dted "Raster")
