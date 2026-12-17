add_executable(grass-d-mapgraph main.cpp read_line.cpp do_graph.cpp graphics.cpp)
target_link_libraries(grass-d-mapgraph PRIVATE grass-display grass-raster grass-gis)
target_include_directories(grass-d-mapgraph PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-d-mapgraph PROPERTIES
    OUTPUT_NAME d.mapgraph
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-mapgraph "Display")
