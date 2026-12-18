add_library(grass-volume-octree STATIC oct.cpp dataoct.cpp)
target_include_directories(grass-volume-octree PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-volume-octree PRIVATE grass-gis)
target_folder(grass-volume-octree "Contributed")

add_library(grass-volume-rst-solver STATIC user2.cpp user4.cpp)
target_link_libraries(grass-volume-rst-solver PRIVATE grass-volume-octree grass-g3d)
target_folder(grass-volume-rst-solver "Contributed")

add_executable(grass-s-vol-rst main.cpp user1.cpp user3.cpp)
target_link_libraries(grass-s-vol-rst PRIVATE
    grass-volume-rst-solver grass-volume-octree grass-g3d grass-bitmap grass-gis)
set_target_properties(grass-s-vol-rst PROPERTIES
    OUTPUT_NAME s.vol.rst
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-vol-rst "Contributed")

grass_install_commands(contributed-volume grass-s-vol-rst)
