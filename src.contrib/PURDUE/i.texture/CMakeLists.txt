add_executable(grass-i-texture main.cpp texture.cpp)
target_link_libraries(grass-i-texture PRIVATE  grass-gis)
target_include_directories(grass-i-texture PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-i-texture PROPERTIES
    OUTPUT_NAME i.texture
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-texture "Contributed")

grass_install_commands(contributed-raster grass-i-texture)
