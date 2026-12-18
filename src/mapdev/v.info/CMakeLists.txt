add_executable(grass-v-info main.cpp)
target_link_libraries(grass-v-info PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-v-info PROPERTIES
    OUTPUT_NAME v.info
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-info "Vector")

grass_install_commands(vector-ascii grass-v-info)
