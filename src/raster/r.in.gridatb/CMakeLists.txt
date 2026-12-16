add_executable(grass-r-in-gridatb main.cpp file_io.cpp)
target_link_libraries(grass-r-in-gridatb PRIVATE grass-gis)
set_target_properties(grass-r-in-gridatb PROPERTIES
    OUTPUT_NAME r.in.gridatb
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-gridatb "Raster")
