add_library(grass-vector-measurements STATIC measurements.cpp)
target_link_libraries(grass-vector-measurements PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-measurements "Vector")
