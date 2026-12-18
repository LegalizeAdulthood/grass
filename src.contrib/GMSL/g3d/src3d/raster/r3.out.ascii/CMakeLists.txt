add_executable(grass-r3-out-ascii main.cpp)
target_link_libraries(grass-r3-out-ascii PRIVATE grass-g3d grass-gis)
set_target_properties(grass-r3-out-ascii PROPERTIES
    OUTPUT_NAME r3.out.ascii
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r3-out-ascii "Contributed")

grass_install_commands(contributed-volume grass-r3-out-ascii)
