add_executable(grass-d-colorlist main.cpp)
target_link_libraries(grass-d-colorlist PRIVATE grass-display grass-gis)
target_include_directories(grass-d-colorlist PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-colorlist PROPERTIES
    OUTPUT_NAME d.colorlist
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-colorlist "Display")
