add_library(grass-vector-projection STATIC setenv.cpp vector_projection.cpp)
target_include_directories(grass-vector-projection PUBLIC "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-vector-projection PUBLIC grass-proj PRIVATE grass-gis)
target_folder(grass-vector-projection "Vector")

include("${PROJECT_SOURCE_DIR}/src/mapdev/private/VectorInterchange.cmake")
add_executable(grass-v-proj main.cpp)
target_vector_interchange(grass-v-proj)
target_link_libraries(grass-v-proj PRIVATE
    grass-vector-projection grass-vector-coordinate-output grass-vect32)
add_dependencies(grass-v-proj grass-v-support)
set_target_properties(grass-v-proj PROPERTIES
    OUTPUT_NAME v.proj
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-proj "Vector")
