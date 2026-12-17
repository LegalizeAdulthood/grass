add_library(grass-vector-bubble-geometry STATIC bubble_geometry.cpp)
target_folder(grass-vector-bubble-geometry "Vector")

include("${PROJECT_SOURCE_DIR}/src/mapdev/private/VectorInterchange.cmake")
add_executable(grass-v-bubble main.cpp)
target_vector_interchange(grass-v-bubble)
target_link_libraries(grass-v-bubble PRIVATE grass-vector-bubble-geometry
    grass-vector-coordinate-output grass-vect32 grass-dig-atts)
add_dependencies(grass-v-bubble grass-v-support)
set_target_properties(grass-v-bubble PROPERTIES
    OUTPUT_NAME v.bubble
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-bubble "Vector")
