include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_library(grass-d-display-menu STATIC color.cpp digitize.cpp do_exit.cpp do_pause.cpp gorun.cpp histo.cpp label.cpp legend.cpp menu_disp.cpp menu_info.cpp msurement.cpp scale.cpp)
target_process_features(grass-d-display-menu)
target_link_libraries(grass-d-display-menu PRIVATE grass-d grass-display grass-raster grass-gis grass-vask)
target_folder(grass-d-display-menu "Display")

add_library(grass-d-display-navigation STATIC cell3d.cpp cell_map.cpp show_cell.cpp show_leg.cpp show_region.cpp site.cpp use_mouse.cpp vect_map.cpp zoom.cpp)
target_link_libraries(grass-d-display-navigation PRIVATE
    grass-d-display-menu grass-d grass-display grass-raster grass-gis grass-vask)
target_folder(grass-d-display-navigation "Display")

add_executable(grass-d-display menu_main.cpp setup.cpp)
target_link_libraries(grass-d-display PRIVATE
    grass-d-display-menu grass-d-display-navigation grass-d-display-menu
    grass-d grass-display grass-raster grass-gis grass-vask)
set_target_properties(grass-d-display PROPERTIES
    OUTPUT_NAME d.display
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-d-display "Display")

grass_install_interactive(display-composite grass-d-display)
grass_install_frontends(display-composite d.display)
