include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-circle main.cpp readsites.cpp)
target_process_features(grass-v-circle)
add_dependencies(grass-v-circle grass-v-support)
target_link_libraries(grass-v-circle PRIVATE grass-vect32 grass-gis)
target_include_directories(grass-v-circle PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-v-circle PROPERTIES
    OUTPUT_NAME v.circle
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-circle "Contributed")

grass_install_commands(contributed-utilities grass-v-circle)
