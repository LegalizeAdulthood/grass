add_library(grass-sites-vector-header STATIC head_info.cpp new_screen.cpp)
target_link_libraries(grass-sites-vector-header PRIVATE grass-vask grass-vect32 grass-gis)
target_folder(grass-sites-vector-header "Sites")
