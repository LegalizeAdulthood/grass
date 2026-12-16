add_library(grass-vector-intersection-edits STATIC
    compress.cpp new_line.cpp remove.cpp)
target_link_libraries(grass-vector-intersection-edits PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-intersection-edits "Vector")

add_library(grass-vector-intersection-geometry STATIC
    break2.cpp graphic.cpp intersect.cpp linecros.cpp spag2.cpp)
target_link_libraries(grass-vector-intersection-geometry PRIVATE
    grass-vector-intersection-edits grass-vect32 grass-gis)
target_folder(grass-vector-intersection-geometry "Vector")
