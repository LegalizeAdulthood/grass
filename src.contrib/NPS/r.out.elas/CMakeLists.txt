add_executable(grass-r-out-elas main.cpp)
target_link_libraries(grass-r-out-elas PRIVATE grass-gis)
target_include_directories(grass-r-out-elas PRIVATE "${PROJECT_SOURCE_DIR}/src.contrib/NPS"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-r-out-elas PROPERTIES
    OUTPUT_NAME r.out.elas
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-elas "Raster")
grass_install_commands(raster-elas grass-r-out-elas)
