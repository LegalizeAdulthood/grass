add_library(grass-vector-clip-storage STATIC
    alloc.cpp array.cpp bbox.cpp mod.cpp sort.cpp theta.cpp tools.cpp)
target_link_libraries(grass-vector-clip-storage PRIVATE grass-gis grass-vect32 grass-linkm)
target_folder(grass-vector-clip-storage "Vector")
