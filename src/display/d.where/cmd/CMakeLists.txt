add_executable(grass-d-where main.cpp where.cpp b_w_line.cpp)
target_link_libraries(grass-d-where PRIVATE grass-display grass-raster grass-proj grass-gis)
target_include_directories(grass-d-where PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-where PROPERTIES
    OUTPUT_NAME d.where
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-where "Display")

grass_install_commands(display-query grass-d-where)
