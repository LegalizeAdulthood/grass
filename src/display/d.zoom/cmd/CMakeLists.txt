add_executable(grass-d-zoom main.cpp ask.cpp box.cpp center.cpp returns.cpp zoom.cpp redraw.cpp set.cpp print.cpp)
target_link_libraries(grass-d-zoom PRIVATE grass-display grass-raster grass-vect32 grass-datetime grass-gis)
target_include_directories(grass-d-zoom PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-zoom PROPERTIES
    OUTPUT_NAME d.zoom
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-zoom "Display")

grass_install_commands(display-zoom grass-d-zoom)
