add_library(grass-casc2d-rain STATIC read_gage_file.cpp rain_thiessen.cpp rain_sq_dis.cpp state.cpp)
target_link_libraries(grass-casc2d-rain PRIVATE grass-gis grass-gmath)
target_folder(grass-casc2d-rain "Contributed")
