add_library(grass-site-sweep STATIC
    sw_edgelist.cpp sw_geometry.cpp sw_heap.cpp sw_memory.cpp sw_state.cpp
    sw_voronoi.cpp)
target_folder(grass-site-sweep "Sites")

add_executable(grass-s-sweep sw_main.cpp sw_output.cpp)
target_link_libraries(grass-s-sweep PRIVATE grass-site-sweep)
set_target_properties(grass-s-sweep PROPERTIES
    OUTPUT_NAME s.sweep
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-s-sweep "Sites")
