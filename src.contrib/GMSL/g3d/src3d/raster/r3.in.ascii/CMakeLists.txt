add_executable(grass-r3-in-ascii main.cpp)
target_link_libraries(grass-r3-in-ascii PRIVATE grass-g3d grass-gis)
set_target_properties(grass-r3-in-ascii PROPERTIES
    OUTPUT_NAME r3.in.ascii
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r3-in-ascii "Contributed")

grass_install_commands(contributed-volume grass-r3-in-ascii)
