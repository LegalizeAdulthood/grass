add_executable(grass-v-out-e00 v.out.e00.cpp)
target_link_libraries(grass-v-out-e00 PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-v-out-e00 PROPERTIES
    OUTPUT_NAME v.out.e00
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-e00 "Vector")
