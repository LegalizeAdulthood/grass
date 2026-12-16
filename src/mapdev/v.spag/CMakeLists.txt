add_library(grass-vector-intersection-edits STATIC
    compress.cpp new_line.cpp remove.cpp)
target_link_libraries(grass-vector-intersection-edits PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-intersection-edits "Vector")

add_library(grass-vector-intersection-geometry STATIC
    break2.cpp graphic.cpp intersect.cpp linecros.cpp spag2.cpp)
target_link_libraries(grass-vector-intersection-geometry PRIVATE
    grass-vector-intersection-edits grass-vect32 grass-gis)
target_folder(grass-vector-intersection-geometry "Vector")

add_executable(grass-v-spag main2.cpp)
target_link_libraries(grass-v-spag PRIVATE
    grass-vector-intersection-geometry grass-vector-intersection-edits
    grass-vector-build grass-vect32 grass-dig-atts grass-gis)
set_target_properties(grass-v-spag PROPERTIES
    OUTPUT_NAME v.spag
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-spag "Vector")
