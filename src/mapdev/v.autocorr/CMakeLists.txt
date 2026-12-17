add_library(grass-vector-polygon-adjacency STATIC polygon_adjacency.cpp)
target_link_libraries(grass-vector-polygon-adjacency PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-polygon-adjacency "Vector")
