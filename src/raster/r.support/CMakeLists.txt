add_library(grass-r-support-histogram STATIC histogram.cpp)
target_link_libraries(grass-r-support-histogram PUBLIC grass-gis)
target_folder(grass-r-support-histogram "Raster")

add_subdirectory(cmd)
add_subdirectory(inter)
