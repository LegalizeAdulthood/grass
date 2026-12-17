add_library(grass-vector-raster-page STATIC raster_page.cpp)
target_link_libraries(grass-vector-raster-page PRIVATE grass-gis)
target_folder(grass-vector-raster-page "Vector")

add_library(grass-vector-raster-features STATIC raster_features.cpp)
target_link_libraries(grass-vector-raster-features PRIVATE
    grass-vector-raster-page grass-vect32 grass-gis)
target_folder(grass-vector-raster-features "Vector")

add_executable(grass-v-to-rast main.cpp)
target_link_libraries(grass-v-to-rast PRIVATE
    grass-vector-raster-features grass-vector-raster-page grass-vect32 grass-gis)
set_target_properties(grass-v-to-rast PROPERTIES
    OUTPUT_NAME v.to.rast
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-to-rast "Vector")
