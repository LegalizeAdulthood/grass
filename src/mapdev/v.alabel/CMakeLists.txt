add_executable(grass-v-alabel main.cpp)
target_link_libraries(grass-v-alabel PRIVATE grass-vector-autolabel)
add_dependencies(grass-v-alabel grass-v-support)
set_target_properties(grass-v-alabel PROPERTIES
    OUTPUT_NAME v.alabel
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-alabel "Vector")
