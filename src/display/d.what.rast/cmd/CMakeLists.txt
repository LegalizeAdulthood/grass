add_executable(grass-d-what-rast main.cpp opencell.cpp show.cpp what.cpp)
target_link_libraries(grass-d-what-rast PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-what-rast PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-what-rast PROPERTIES
    OUTPUT_NAME d.what.rast
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-what-rast "Display")

grass_install_commands(display-query grass-d-what-rast)
