add_library(grass-vector-polyline-walk STATIC line_coords.cpp walk.cpp)
target_link_libraries(grass-vector-polyline-walk PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-polyline-walk "Vector")
