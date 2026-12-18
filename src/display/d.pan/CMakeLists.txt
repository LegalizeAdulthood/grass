add_executable(grass-d-pan main.cpp ask.cpp center.cpp returns.cpp pan.cpp redraw.cpp)
target_link_libraries(grass-d-pan PRIVATE grass-display grass-raster grass-vect32 grass-datetime grass-gis)
target_include_directories(grass-d-pan PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-pan PROPERTIES
    OUTPUT_NAME d.pan
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-pan "Display")

grass_install_commands(display-composite grass-d-pan)
