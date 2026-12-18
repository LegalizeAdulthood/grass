add_executable(grass-v-rmedge main.cpp rmedge.cpp)
target_link_libraries(grass-v-rmedge PRIVATE grass-vect32 grass-dig-atts grass-gis)
target_include_directories(grass-v-rmedge PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-v-rmedge PROPERTIES
    OUTPUT_NAME v.rmedge
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-rmedge "Contributed")

grass_install_commands(contributed-utilities grass-v-rmedge)
