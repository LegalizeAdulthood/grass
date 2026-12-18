include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-circle-inter main.cpp)
target_process_features(grass-v-circle-inter)
target_link_libraries(grass-v-circle-inter PRIVATE grass-gis grass-vect32)
set(circle_command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND circle_command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-v-circle-inter PRIVATE
    GRASS_COMMAND_DIRECTORY="${circle_command_directory}")
add_dependencies(grass-v-circle-inter grass-v-circle)
set_target_properties(grass-v-circle-inter PROPERTIES
    OUTPUT_NAME v.circle
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-v-circle-inter "Contributed")

grass_install_interactive(contributed-utilities grass-v-circle-inter)
grass_install_frontends(contributed-utilities v.circle)
