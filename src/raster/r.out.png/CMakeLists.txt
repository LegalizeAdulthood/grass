add_executable(grass-r-out-png r.out.png.cpp)
target_include_directories(grass-r-out-png PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-out-png PRIVATE grass-gis PNG::PNG)
set_target_properties(grass-r-out-png PROPERTIES
    OUTPUT_NAME r.out.png
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-png "Raster")

grass_install_commands(raster-png grass-r-out-png)
