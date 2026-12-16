add_executable(grass-v-out-atlas main.cpp write.cpp)
target_link_libraries(grass-v-out-atlas PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-v-out-atlas PROPERTIES
    OUTPUT_NAME v.out.atlas
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-atlas "Vector")
