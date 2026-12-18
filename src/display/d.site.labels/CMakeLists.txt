add_executable(grass-d-site-labels main.cpp do_labels.cpp)
target_link_libraries(grass-d-site-labels PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-site-labels PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-site-labels PROPERTIES
    OUTPUT_NAME d.site.labels
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-site-labels "Display")

grass_install_commands(display-labels grass-d-site-labels)
