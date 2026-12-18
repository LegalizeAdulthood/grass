include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-v-area main.cpp where_am_i.cpp area_perim.cpp perimeter.cpp clip.cpp)
target_process_features(grass-v-area)
add_dependencies(grass-v-area grass-d-vect)
target_link_libraries(grass-v-area PRIVATE grass-display grass-raster grass-vect32 grass-gis)
target_include_directories(grass-v-area PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-v-area PROPERTIES
    OUTPUT_NAME v.area
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-area "Vector")

target_compile_definitions(grass-v-area PRIVATE GRASS_COMMAND_DIRECTORY="cmd")
grass_install_commands(display-interactive grass-v-area)
