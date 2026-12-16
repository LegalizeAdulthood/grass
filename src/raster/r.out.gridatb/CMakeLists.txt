add_executable(grass-r-out-gridatb main.cpp file_io.cpp)
target_link_libraries(grass-r-out-gridatb PRIVATE grass-gis)
set_target_properties(grass-r-out-gridatb PROPERTIES
    OUTPUT_NAME r.out.gridatb
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-gridatb "Raster")
