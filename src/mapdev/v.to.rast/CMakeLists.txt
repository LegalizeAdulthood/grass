add_library(grass-vector-raster-page STATIC raster_page.cpp)
target_link_libraries(grass-vector-raster-page PRIVATE grass-gis)
target_folder(grass-vector-raster-page "Vector")

add_library(grass-vector-raster-features STATIC raster_features.cpp)
target_link_libraries(grass-vector-raster-features PRIVATE
    grass-vector-raster-page grass-vect32 grass-gis)
target_folder(grass-vector-raster-features "Vector")
