add_executable(grass-s-in-ascii main.cpp get_site.cpp)
target_include_directories(grass-s-in-ascii PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-s-in-ascii PRIVATE grass-gis)
set_target_properties(grass-s-in-ascii PROPERTIES
    OUTPUT_NAME s.in.ascii
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-in-ascii "Sites")

grass_install_commands(sites-ascii grass-s-in-ascii)
