add_executable(grass-d-rast-num number.cpp)
target_link_libraries(grass-d-rast-num PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-rast-num PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-rast-num PROPERTIES
    OUTPUT_NAME d.rast.num
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-rast-num "Display")

grass_install_commands(display-edit grass-d-rast-num)
