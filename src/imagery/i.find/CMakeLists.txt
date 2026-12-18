add_executable(grass-i-find main.cpp)
target_link_libraries(grass-i-find PRIVATE grass-gis)
set_target_properties(grass-i-find PROPERTIES
    OUTPUT_NAME i.find
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-find "Imagery")

grass_install_commands(imagery-group grass-i-find)
