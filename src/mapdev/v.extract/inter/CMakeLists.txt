include("${PROJECT_SOURCE_DIR}/src/mapdev/private/VectorInterchange.cmake")
add_vector_interchange(grass-v-extract-inter v.extract main.cpp)
add_dependencies(grass-v-extract-inter grass-v-extract)
