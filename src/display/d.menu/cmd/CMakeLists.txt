add_executable(grass-d-menu main.cpp)
target_link_libraries(grass-d-menu PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-menu PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-menu PROPERTIES
    OUTPUT_NAME d.menu
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-menu "Display")
