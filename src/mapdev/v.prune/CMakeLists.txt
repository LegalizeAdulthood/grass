add_executable(grass-v-prune v.prune.cpp)
target_link_libraries(grass-v-prune PRIVATE grass-gis grass-vect32 grass-dig-atts)
set_target_properties(grass-v-prune PROPERTIES
    OUTPUT_NAME v.prune
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-prune "Vector")

include("${CMAKE_CURRENT_LIST_DIR}/../private/VectorInterchange.cmake")
add_vector_interchange(grass-v-prune-inter v.prune prune.cpp)
add_dependencies(grass-v-prune-inter grass-v-prune)
