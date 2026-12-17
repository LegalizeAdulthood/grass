add_library(grass-volume-octree STATIC oct.cpp dataoct.cpp)
target_include_directories(grass-volume-octree PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-volume-octree PRIVATE grass-gis)
target_folder(grass-volume-octree "Contributed")
