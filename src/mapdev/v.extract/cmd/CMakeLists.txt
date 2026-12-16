add_library(grass-vector-extraction STATIC xtract_area.cpp xtract_line.cpp)
target_link_libraries(grass-vector-extraction PRIVATE grass-gis grass-vect32)
target_folder(grass-vector-extraction "Vector")

include("${PROJECT_SOURCE_DIR}/src/mapdev/private/VectorInterchange.cmake")
add_executable(grass-v-extract main.cpp)
target_vector_interchange(grass-v-extract)
target_link_libraries(grass-v-extract PRIVATE grass-vector-extraction grass-vect32)
add_dependencies(grass-v-extract grass-v-support)
set_target_properties(grass-v-extract PROPERTIES
    OUTPUT_NAME v.extract
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-extract "Vector")
