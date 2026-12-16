add_library(grass-rst-data STATIC
    dataquad.cpp)
target_include_directories(grass-rst-data PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-rst-data PUBLIC grass-gis)
target_folder(grass-rst-data "Libraries")
