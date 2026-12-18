include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-d-histogram main.cpp get_stats.cpp draw_slice.cpp pie.cpp bar.cpp)
target_link_libraries(grass-d-histogram PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-histogram PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-histogram PROPERTIES
    OUTPUT_NAME d.histogram
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-histogram "Display")
target_process_features(grass-d-histogram)
target_compile_definitions(grass-d-histogram PRIVATE
    GRASS_COMMAND_DIRECTORY="cmd$<$<BOOL:${CMAKE_CONFIGURATION_TYPES}>:/$<CONFIG>>")
add_dependencies(grass-d-histogram grass-r-stats)

grass_install_commands(display-composite grass-d-histogram)
