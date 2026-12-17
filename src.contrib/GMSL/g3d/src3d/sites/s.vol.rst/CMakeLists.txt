add_library(grass-volume-octree STATIC oct.cpp dataoct.cpp)
target_include_directories(grass-volume-octree PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-volume-octree PRIVATE grass-gis)
target_folder(grass-volume-octree "Contributed")

add_library(grass-volume-rst-solver STATIC user2.cpp user4.cpp)
target_link_libraries(grass-volume-rst-solver PRIVATE grass-volume-octree grass-g3d)
target_folder(grass-volume-rst-solver "Contributed")
