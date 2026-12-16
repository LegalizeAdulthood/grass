add_executable(grass-v-rmdup rmdup.cpp)
target_link_libraries(grass-v-rmdup PRIVATE grass-gis grass-vect32)
set_target_properties(grass-v-rmdup PROPERTIES
    OUTPUT_NAME v.rmdup
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-rmdup "Vector")
