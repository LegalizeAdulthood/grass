add_executable(grass-v-sdts-meta-cp main.cpp)
target_link_libraries(grass-v-sdts-meta-cp PRIVATE  grass-gis)
target_include_directories(grass-v-sdts-meta-cp PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-v-sdts-meta-cp PROPERTIES
    OUTPUT_NAME v.sdts.meta.cp
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-sdts-meta-cp "Contributed")

grass_install_commands(contributed-sdts grass-v-sdts-meta-cp)
