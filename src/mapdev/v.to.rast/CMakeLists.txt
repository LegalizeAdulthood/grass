add_library(grass-vector-raster-page STATIC raster_page.cpp)
target_link_libraries(grass-vector-raster-page PRIVATE grass-gis)
target_folder(grass-vector-raster-page "Vector")
