add_library(grass-mapinfo-header STATIC wr_mpinfo_head.cpp)
target_include_directories(grass-mapinfo-header PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-mapinfo-header "Vector")
