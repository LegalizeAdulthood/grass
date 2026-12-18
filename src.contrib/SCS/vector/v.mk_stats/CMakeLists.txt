add_executable(grass-v-mkstats main.cpp do_stats.cpp)
target_link_libraries(grass-v-mkstats PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-v-mkstats PROPERTIES
    OUTPUT_NAME v.mkstats
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-mkstats "Vector/Contributed")

grass_install_commands(contributed-utilities grass-v-mkstats)
