add_executable(grass-d-graph
    allocation.cpp
    do_graph.cpp
    graphics.cpp
    main.cpp)
target_link_libraries(grass-d-graph PRIVATE grass-display grass-raster grass-gis)
set_target_properties(grass-d-graph PROPERTIES
    OUTPUT_NAME d.graph
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-graph "Display")
