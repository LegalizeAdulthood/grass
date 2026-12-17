add_library(grass-site-territory STATIC load.cpp territory.cpp)
target_link_libraries(grass-site-territory PRIVATE grass-gis)
target_folder(grass-site-territory "Sites")
