add_library(grass-median-polish STATIC medpolish.cpp iteration.cpp myprint.cpp)
target_link_libraries(grass-median-polish PRIVATE grass-gis)
target_folder(grass-median-polish "Contributed")
