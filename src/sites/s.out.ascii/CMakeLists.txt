add_executable(grass-s-out-ascii main.cpp)
target_link_libraries(grass-s-out-ascii PRIVATE grass-gis)
set_target_properties(grass-s-out-ascii PROPERTIES
    OUTPUT_NAME s.out.ascii
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-out-ascii "Sites")

grass_install_commands(sites-ascii grass-s-out-ascii)
