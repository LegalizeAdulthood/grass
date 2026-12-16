add_executable(grass-v-timestamp main.cpp)
target_link_libraries(grass-v-timestamp PRIVATE grass-gis grass-vect32)
set_target_properties(grass-v-timestamp PROPERTIES
    OUTPUT_NAME v.timestamp
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-timestamp "Vector")
