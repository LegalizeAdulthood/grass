add_library(grass-paint-label-records STATIC gather.cpp output.cpp update.cpp)
target_link_libraries(grass-paint-label-records PRIVATE grass-gis)
target_folder(grass-paint-label-records "Display")
