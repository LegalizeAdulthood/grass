add_library(grass-sites-vector-header STATIC head_info.cpp new_screen.cpp)
target_link_libraries(grass-sites-vector-header PRIVATE grass-vask grass-vect32 grass-gis)
target_folder(grass-sites-vector-header "Sites")

include("${PROJECT_SOURCE_DIR}/src/mapdev/private/VectorInterchange.cmake")
add_executable(grass-s-to-vect main.cpp)
target_vector_interchange(grass-s-to-vect)
target_link_libraries(grass-s-to-vect PRIVATE grass-sites-vector-header
    grass-vector-coordinate-output grass-vect32 grass-dig-atts)
add_dependencies(grass-s-to-vect grass-v-build)
set_target_properties(grass-s-to-vect PROPERTIES
    OUTPUT_NAME s.to.vect
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-to-vect "Sites")
