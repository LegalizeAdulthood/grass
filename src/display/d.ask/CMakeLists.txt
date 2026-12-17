include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-d-ask main.cpp)
target_link_libraries(grass-d-ask PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-ask PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-ask PROPERTIES
    OUTPUT_NAME d.ask
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-ask "Display")
target_process_features(grass-d-ask)
add_dependencies(grass-d-ask grass-i-find grass-i-ask)
