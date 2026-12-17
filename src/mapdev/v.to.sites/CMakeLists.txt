add_library(grass-vector-site-samples STATIC vector_site_samples.cpp)
target_link_libraries(grass-vector-site-samples PRIVATE grass-vect32 grass-gis)
target_folder(grass-vector-site-samples "Vector")
