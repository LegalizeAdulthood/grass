add_executable(grass-d-rast-edit main.cpp menu.cpp mk_tmp_file.cpp mk_new_layer.cpp draw_grid.cpp edit.cpp)
target_link_libraries(grass-d-rast-edit PRIVATE grass-display grass-raster grass-d grass-vask grass-gis)
target_include_directories(grass-d-rast-edit PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-rast-edit PROPERTIES
    OUTPUT_NAME d.rast.edit
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-d-rast-edit "Display")

grass_install_interactive(display-edit grass-d-rast-edit)
grass_install_frontends(display-edit d.rast.edit)
