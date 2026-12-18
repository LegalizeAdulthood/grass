include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-in-poly main.cpp)
target_process_features(grass-v-in-poly)
add_dependencies(grass-v-in-poly grass-v-support)
target_link_libraries(grass-v-in-poly PRIVATE grass-vect32 grass-dig-atts grass-gis)
target_include_directories(grass-v-in-poly PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-v-in-poly PROPERTIES
    OUTPUT_NAME v.in.poly
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-poly "Contributed")

grass_install_commands(contributed-utilities grass-v-in-poly)
