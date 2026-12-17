add_library(grass-site-sweep STATIC
    sw_edgelist.cpp sw_geometry.cpp sw_heap.cpp sw_memory.cpp sw_state.cpp
    sw_voronoi.cpp)
target_folder(grass-site-sweep "Sites")
