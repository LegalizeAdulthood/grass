add_executable(grass-v-split main.cpp)
target_link_libraries(grass-v-split PRIVATE grass-gis grass-vect32)
set_target_properties(grass-v-split PROPERTIES
    OUTPUT_NAME v.split
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-split "Vector")
