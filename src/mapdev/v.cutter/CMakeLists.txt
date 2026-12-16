add_library(grass-vector-clip-storage STATIC
    alloc.cpp array.cpp bbox.cpp mod.cpp sort.cpp theta.cpp tools.cpp)
target_link_libraries(grass-vector-clip-storage PRIVATE grass-gis grass-vect32 grass-linkm)
target_folder(grass-vector-clip-storage "Vector")

add_library(grass-vector-clip-primitives STATIC
    dump.cpp intersect.cpp linecros.cpp linepnts.cpp point.cpp poly.cpp
    readline.cpp vertex.cpp)
target_link_libraries(grass-vector-clip-primitives PRIVATE
    grass-vector-clip-storage grass-gis grass-vect32)
target_folder(grass-vector-clip-primitives "Vector")
