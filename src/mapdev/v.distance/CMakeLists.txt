add_executable(grass-v-distance main.cpp)
target_include_directories(grass-v-distance PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private"
    "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-v-distance PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-v-distance PROPERTIES
    OUTPUT_NAME v.distance
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-distance "Vector")
