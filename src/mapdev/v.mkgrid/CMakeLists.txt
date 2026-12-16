add_library(grass-vector-grid STATIC write_grid.cpp grid_atts.cpp)
target_link_libraries(grass-vector-grid PRIVATE grass-vect32 grass-dig-atts grass-gis)
target_folder(grass-vector-grid "Vector")
