include("${PROJECT_SOURCE_DIR}/src/mapdev/private/VectorInterchange.cmake")
add_executable(grass-v-from-3 324.cpp)
target_vector_interchange(grass-v-from-3)
target_link_libraries(grass-v-from-3 PRIVATE grass-vect32)
add_dependencies(grass-v-from-3 grass-v-support)
set_target_properties(grass-v-from-3 PROPERTIES
    OUTPUT_NAME v.from.3
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-v-from-3 "Vector")
