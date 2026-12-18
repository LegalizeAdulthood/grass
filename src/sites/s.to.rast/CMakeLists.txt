add_executable(grass-s-to-rast main.cpp write_cell.cpp)
target_link_libraries(grass-s-to-rast PRIVATE grass-gis)
set_target_properties(grass-s-to-rast PROPERTIES
    OUTPUT_NAME s.to.rast
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-to-rast "Sites")

grass_install_commands(sites-raster grass-s-to-rast)
