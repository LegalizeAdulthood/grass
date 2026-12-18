add_executable(grass-m-dem-extract main.cpp usgs_buf.cpp usgs_hdr.cpp usgs_num.cpp usgs_init.cpp getgrid.cpp get_prof.cpp)
target_link_libraries(grass-m-dem-extract PRIVATE grass-rotate-elevation grass-gis)
set_target_properties(grass-m-dem-extract PROPERTIES
    OUTPUT_NAME m.dem.extract
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-dem-extract "Miscellaneous")
target_include_directories(grass-m-dem-extract PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")

grass_install_commands(misc-dem grass-m-dem-extract)
