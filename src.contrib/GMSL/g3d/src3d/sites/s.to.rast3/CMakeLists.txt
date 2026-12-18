add_executable(grass-s-to-rast3 main.cpp)
target_link_libraries(grass-s-to-rast3 PRIVATE grass-volume-sites grass-g3d grass-gis)
set_target_properties(grass-s-to-rast3 PROPERTIES
    OUTPUT_NAME s.to.rast3
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-to-rast3 "Contributed")

grass_install_commands(contributed-volume grass-s-to-rast3)
