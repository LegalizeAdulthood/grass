add_executable(grass-i-ask main.cpp popup.cpp)
target_link_libraries(grass-i-ask PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-i-ask PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-i-ask PROPERTIES
    OUTPUT_NAME i.ask
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-i-ask "Imagery")
