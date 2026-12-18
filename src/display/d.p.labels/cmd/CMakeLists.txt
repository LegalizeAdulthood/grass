add_executable(grass-d-paint-labels main.cpp do_labels.cpp)
target_link_libraries(grass-d-paint-labels PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-paint-labels PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-paint-labels PROPERTIES
    OUTPUT_NAME d.paint.labels
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-paint-labels "Display")

grass_install_commands(display-labels grass-d-paint-labels)
