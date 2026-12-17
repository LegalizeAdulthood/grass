add_library(grass-site-cell-statistics STATIC cell_site.cpp univar.cpp)
target_link_libraries(grass-site-cell-statistics PRIVATE grass-gis)
target_folder(grass-site-cell-statistics "Sites")
