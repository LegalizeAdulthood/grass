add_library(grass-vector-dot-placement STATIC put_dots.cpp)
target_link_libraries(grass-vector-dot-placement PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-dot-placement "Vector")

add_executable(grass-v-random main.cpp)
target_link_libraries(grass-v-random PRIVATE
    grass-vector-dot-placement grass-vect32 grass-gis)
set_target_properties(grass-v-random PROPERTIES
    OUTPUT_NAME v.random
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-random "Vector")
