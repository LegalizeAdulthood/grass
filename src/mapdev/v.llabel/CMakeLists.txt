add_executable(grass-v-llabel main.cpp)
target_link_libraries(grass-v-llabel PRIVATE grass-vector-autolabel)
add_dependencies(grass-v-llabel grass-v-support)
set_target_properties(grass-v-llabel PROPERTIES
    OUTPUT_NAME v.llabel
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-llabel "Vector")
