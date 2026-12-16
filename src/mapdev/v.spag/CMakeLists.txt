add_library(grass-vector-intersection-edits STATIC
    compress.cpp new_line.cpp remove.cpp)
target_link_libraries(grass-vector-intersection-edits PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-intersection-edits "Vector")
