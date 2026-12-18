add_executable(grass-d-what-vect main.cpp what.cpp flash.cpp attr.cpp openvect.cpp)
target_link_libraries(grass-d-what-vect PRIVATE grass-display grass-raster grass-vect32 grass-dbmi grass-gis)
target_include_directories(grass-d-what-vect PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-what-vect PROPERTIES
    OUTPUT_NAME d.what.vect
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-what-vect "Display")

grass_install_commands(display-query grass-d-what-vect)
