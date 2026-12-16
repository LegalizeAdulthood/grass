add_library(grass-r-info-report STATIC cmd/report.cpp cmd/reclas_txt.cpp)
target_link_libraries(grass-r-info-report PUBLIC grass-gis)
target_folder(grass-r-info-report "Raster")

add_subdirectory(cmd)
add_subdirectory(inter)
