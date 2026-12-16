add_library(grass-rst-tree STATIC
    tree.cpp)
target_include_directories(grass-rst-tree PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-rst-tree PUBLIC grass-rst-data grass-gis)
target_folder(grass-rst-tree "Libraries")
