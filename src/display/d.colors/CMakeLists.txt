add_executable(grass-d-colors main.cpp curses.cpp sigint.cpp set_sigs.cpp get_info.cpp interact.cpp tbl_toggle.cpp)
target_link_libraries(grass-d-colors PRIVATE grass-display grass-raster grass-vask grass-gis)
target_include_directories(grass-d-colors PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-colors PROPERTIES
    OUTPUT_NAME d.colors
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-colors "Display")

grass_install_commands(display-composite grass-d-colors)
