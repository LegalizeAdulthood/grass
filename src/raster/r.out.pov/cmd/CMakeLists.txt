add_executable(grass-r-out-pov main.cpp)
target_link_libraries(grass-r-out-pov PRIVATE grass-gis)
set_target_properties(grass-r-out-pov PROPERTIES
    OUTPUT_NAME r.out.pov
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-pov "Raster")
