add_executable(grass-s-vol-idw main.cpp)
target_link_libraries(grass-s-vol-idw PRIVATE grass-volume-sites grass-g3d grass-gis)
set_target_properties(grass-s-vol-idw PROPERTIES
    OUTPUT_NAME s.vol.idw
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-vol-idw "Contributed")

grass_install_commands(contributed-volume grass-s-vol-idw)
