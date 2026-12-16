add_library(grass-vector-reclass-rules STATIC parse.cpp)
target_link_libraries(grass-vector-reclass-rules PRIVATE grass-gis)
target_folder(grass-vector-reclass-rules "Vector")

add_library(grass-vector-reclass-geometry STATIC geometry.cpp)
target_link_libraries(grass-vector-reclass-geometry PRIVATE
    grass-vector-reclass-rules grass-vect32 grass-dig-atts grass-gis)
target_folder(grass-vector-reclass-geometry "Vector")

add_executable(grass-v-reclass main.cpp)
target_include_directories(grass-v-reclass PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private"
    "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-v-reclass PRIVATE
    grass-vector-reclass-geometry grass-vector-reclass-rules grass-gis)
set_target_properties(grass-v-reclass PROPERTIES
    OUTPUT_NAME v.reclass
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-reclass "Vector")
