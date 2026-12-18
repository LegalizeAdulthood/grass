add_executable(grass-d-label main.cpp label.cpp)
target_link_libraries(grass-d-label PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-label PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-label PROPERTIES
    OUTPUT_NAME d.label
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-label "Display")

grass_install_commands(display-labels grass-d-label)
