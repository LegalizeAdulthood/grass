add_executable(grass-s-info main.cpp describe.cpp)
target_link_libraries(grass-s-info PRIVATE grass-gis)
set_target_properties(grass-s-info PROPERTIES
    OUTPUT_NAME s.info
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-info "Sites")

grass_install_commands(sites-raster grass-s-info)
