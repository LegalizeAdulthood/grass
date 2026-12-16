add_executable(grass-v-stats v.stats.cpp)
target_link_libraries(grass-v-stats PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-v-stats PROPERTIES
    OUTPUT_NAME v.stats
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-stats "Vector")
