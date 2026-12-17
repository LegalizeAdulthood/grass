include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_library(grass-d-display-menu STATIC color.cpp digitize.cpp do_exit.cpp do_pause.cpp gorun.cpp histo.cpp label.cpp legend.cpp menu_disp.cpp menu_info.cpp msurement.cpp scale.cpp)
target_process_features(grass-d-display-menu)
target_link_libraries(grass-d-display-menu PRIVATE grass-d grass-display grass-raster grass-gis grass-vask)
target_folder(grass-d-display-menu "Display")
