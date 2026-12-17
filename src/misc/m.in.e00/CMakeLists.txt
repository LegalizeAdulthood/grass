add_library(grass-e00-reader OBJECT e00read.cpp)
target_link_libraries(grass-e00-reader PRIVATE grass-gis)
target_folder(grass-e00-reader "Miscellaneous")
