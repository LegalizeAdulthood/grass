add_library(grass-contour-chain STATIC label_lines.cpp line_center.cpp)
target_link_libraries(grass-contour-chain PRIVATE grass-vect32)
target_folder(grass-contour-chain "Vector")

include("${PROJECT_SOURCE_DIR}/src/mapdev/private/VectorInterchange.cmake")
add_executable(grass-v-cadlabel v.cadlabel.cpp corridor.cpp)
target_vector_interchange(grass-v-cadlabel)
target_link_libraries(grass-v-cadlabel PRIVATE
    grass-contour-chain grass-vect32 grass-dig-atts)
add_dependencies(grass-v-cadlabel grass-v-support)
set_target_properties(grass-v-cadlabel PROPERTIES
    OUTPUT_NAME v.cadlabel
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-cadlabel "Vector")
