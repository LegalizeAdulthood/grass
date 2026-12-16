add_library(grass-vector-extraction STATIC xtract_area.cpp xtract_line.cpp)
target_link_libraries(grass-vector-extraction PRIVATE grass-gis grass-vect32)
target_folder(grass-vector-extraction "Vector")
