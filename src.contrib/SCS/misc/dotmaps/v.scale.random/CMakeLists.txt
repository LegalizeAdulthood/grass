include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-scale-random main.cpp)
target_process_features(grass-v-scale-random)
target_link_libraries(grass-v-scale-random PRIVATE grass-gis)
target_include_directories(grass-v-scale-random PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set(dot_command_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND dot_command_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-v-scale-random PRIVATE
    GRASS_COMMAND_DIRECTORY="${dot_command_directory}")
add_dependencies(grass-v-scale-random grass-v-random-scs)
set_target_properties(grass-v-scale-random PROPERTIES
    OUTPUT_NAME v.scale.random
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-scale-random "Contributed")

grass_install_commands(contributed-utilities grass-v-scale-random)
