add_executable(grass-r-in-elas main.cpp)
target_link_libraries(grass-r-in-elas PRIVATE grass-gis)
target_include_directories(grass-r-in-elas PRIVATE "${PROJECT_SOURCE_DIR}/src.contrib/NPS"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-r-in-elas PROPERTIES
    OUTPUT_NAME r.in.elas
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-elas "Raster")
grass_install_commands(raster-elas grass-r-in-elas)
