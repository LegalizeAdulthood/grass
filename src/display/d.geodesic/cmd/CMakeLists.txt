add_executable(grass-d-geodesic main.cpp mouse.cpp plot.cpp)
target_link_libraries(grass-d-geodesic PRIVATE grass-display grass-raster grass-d grass-gis)
target_include_directories(grass-d-geodesic PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-geodesic PROPERTIES
    OUTPUT_NAME d.geodesic
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-geodesic "Display")
