add_executable(grass-d-barscale main.cpp draw_scale.cpp mouse.cpp)
target_link_libraries(grass-d-barscale PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-barscale PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-barscale PROPERTIES
    OUTPUT_NAME d.barscale
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-barscale "Display")
