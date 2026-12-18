add_executable(grass-r-in-tang r.in.tang.cpp)
target_link_libraries(grass-r-in-tang PRIVATE  grass-gis)
target_include_directories(grass-r-in-tang PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-r-in-tang PROPERTIES
    OUTPUT_NAME r.in.tang
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-tang "Contributed")

grass_install_commands(contributed-raster grass-r-in-tang)
