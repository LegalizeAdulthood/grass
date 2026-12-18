add_executable(grass-d-extend main.cpp)
target_link_libraries(grass-d-extend PRIVATE grass-display grass-raster grass-vect32 grass-datetime grass-gis)
target_include_directories(grass-d-extend PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-extend PROPERTIES
    OUTPUT_NAME d.extend
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-extend "Display")

include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
target_process_features(grass-d-extend)
add_dependencies(grass-d-extend grass-g-region)

grass_install_commands(display-composite grass-d-extend)
