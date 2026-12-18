add_library(grass-paint-label-records STATIC gather.cpp output.cpp update.cpp)
target_link_libraries(grass-paint-label-records PRIVATE grass-gis)
target_folder(grass-paint-label-records "Display")

add_library(grass-paint-label-editor-display STATIC display.cpp do_label.cpp get_loc.cpp in_window.cpp opencell.cpp show.cpp show_a_label.cpp where.cpp)
target_link_libraries(grass-paint-label-editor-display PRIVATE grass-paint-label-records grass-display grass-raster grass-gis)
target_folder(grass-paint-label-editor-display "Display")
target_include_directories(grass-paint-label-editor-display PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")

add_executable(grass-d-labels main.cpp check_resp.cpp modify.cpp proc_new.cpp proc_old.cpp setup.cpp)
target_link_libraries(grass-d-labels PRIVATE
    grass-paint-label-editor-display grass-paint-label-records grass-vask grass-display grass-raster grass-gis)
target_include_directories(grass-d-labels PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-labels PROPERTIES
    OUTPUT_NAME d.labels
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-d-labels "Display")

grass_install_interactive(display-labels grass-d-labels)
grass_install_frontends(display-labels d.labels)
