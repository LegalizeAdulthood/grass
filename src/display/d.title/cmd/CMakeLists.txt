add_executable(grass-d-title main.cpp fancy.cpp normal.cpp)
target_link_libraries(grass-d-title PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-title PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-title PROPERTIES
    OUTPUT_NAME d.title
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-title "Display")
