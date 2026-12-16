add_executable(grass-v-label main.cpp)
target_link_libraries(grass-v-label PRIVATE grass-gis grass-vect32)
set_target_properties(grass-v-label PROPERTIES
    OUTPUT_NAME v.label
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-label "Vector")
