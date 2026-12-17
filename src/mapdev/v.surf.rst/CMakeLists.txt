add_library(grass-spline-raster-scratch STATIC raster_scratch.cpp)
target_link_libraries(grass-spline-raster-scratch PRIVATE grass-gis)
target_folder(grass-spline-raster-scratch "Vector")
