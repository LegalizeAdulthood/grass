add_executable(grass-s-hull hull.cpp)
target_link_libraries(grass-s-hull PRIVATE grass-vector-coordinate-output grass-vect32 grass-dig-atts grass-gis)
set_target_properties(grass-s-hull PROPERTIES
    OUTPUT_NAME s.hull
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-hull "Sites")

include("${PROJECT_SOURCE_DIR}/src/mapdev/private/VectorInterchange.cmake")
target_vector_interchange(grass-s-hull)
add_dependencies(grass-s-hull grass-v-support)
