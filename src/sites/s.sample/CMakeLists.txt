add_library(grass-site-sample-methods STATIC nearest.cpp bilinear.cpp cubic.cpp utils.cpp)
target_link_libraries(grass-site-sample-methods PRIVATE grass-gis)
target_folder(grass-site-sample-methods "Sites")
