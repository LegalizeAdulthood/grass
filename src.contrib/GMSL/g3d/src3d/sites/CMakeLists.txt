add_library(grass-volume-sites STATIC volume_sites.cpp)
target_include_directories(grass-volume-sites PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-volume-sites PRIVATE grass-gis)
target_folder(grass-volume-sites "Contributed")

add_subdirectory(s.to.rast3)
add_subdirectory(s.vol.idw)
add_subdirectory(s.vol.rst)
