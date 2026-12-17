add_executable(grass-d-rhumbline main.cpp mouse.cpp plot.cpp)
target_link_libraries(grass-d-rhumbline PRIVATE grass-display grass-raster grass-d grass-gis)
target_include_directories(grass-d-rhumbline PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-rhumbline PROPERTIES
    OUTPUT_NAME d.rhumbline
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-rhumbline "Display")
