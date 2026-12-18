add_executable(grass-d-what-sites main.cpp loadsites.cpp show.cpp what.cpp)
target_link_libraries(grass-d-what-sites PRIVATE grass-display grass-raster grass-datetime grass-gis)
target_include_directories(grass-d-what-sites PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-what-sites PROPERTIES
    OUTPUT_NAME d.what.sites
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-what-sites "Display")

grass_install_commands(display-query grass-d-what-sites)
