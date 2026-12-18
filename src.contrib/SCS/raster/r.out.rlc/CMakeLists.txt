add_executable(grass-r-out-rlc main.cpp)
target_link_libraries(grass-r-out-rlc PRIVATE grass-gis)
set_target_properties(grass-r-out-rlc PROPERTIES
    OUTPUT_NAME r.out.rlc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-rlc "Raster/Contributed")

grass_install_commands(contributed-raster grass-r-out-rlc)
