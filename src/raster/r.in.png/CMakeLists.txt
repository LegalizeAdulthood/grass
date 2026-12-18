add_executable(grass-r-in-png r.in.png.cpp)
target_link_libraries(grass-r-in-png PRIVATE grass-gis PNG::PNG)
set_target_properties(grass-r-in-png PROPERTIES
    OUTPUT_NAME r.in.png
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-png "Raster")

grass_install_commands(raster-png grass-r-in-png)
