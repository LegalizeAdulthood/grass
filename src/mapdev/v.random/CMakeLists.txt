add_library(grass-vector-dot-placement STATIC put_dots.cpp)
target_link_libraries(grass-vector-dot-placement PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-dot-placement "Vector")
