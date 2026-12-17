add_library(grass-site-file STATIC site_file.cpp)
target_include_directories(grass-site-file PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-site-file PRIVATE grass-gis)
target_folder(grass-site-file "Sites")
