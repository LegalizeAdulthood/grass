add_executable(grass-m-dem-examine main.cpp usgs_buf.cpp usgs_hdr.cpp usgs_num.cpp profile.cpp)
target_link_libraries(grass-m-dem-examine PRIVATE grass-gis)
set_target_properties(grass-m-dem-examine PROPERTIES
    OUTPUT_NAME m.dem.examine
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-dem-examine "Miscellaneous")
target_include_directories(grass-m-dem-examine PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")

grass_install_commands(misc-dem grass-m-dem-examine)
