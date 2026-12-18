add_executable(grass-d-vect-labels main.cpp do_labels.cpp)
target_link_libraries(grass-d-vect-labels PRIVATE grass-display grass-raster grass-vect32 grass-dig-atts grass-gis)
target_include_directories(grass-d-vect-labels PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-vect-labels PROPERTIES
    OUTPUT_NAME d.vect.labels
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-vect-labels "Display")

grass_install_commands(display-labels grass-d-vect-labels)
