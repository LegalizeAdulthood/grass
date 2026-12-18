add_executable(grass-v-sdts-dq-cp main.cpp)
target_link_libraries(grass-v-sdts-dq-cp PRIVATE  grass-gis)
target_include_directories(grass-v-sdts-dq-cp PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-v-sdts-dq-cp PROPERTIES
    OUTPUT_NAME v.sdts.dq.cp
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-sdts-dq-cp "Contributed")

grass_install_commands(contributed-sdts grass-v-sdts-dq-cp)
