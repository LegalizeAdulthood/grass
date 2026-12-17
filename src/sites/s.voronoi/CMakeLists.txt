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

include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_library(grass-site-sweep-client STATIC init_head.cpp site_sweep.cpp)
target_process_features(grass-site-sweep-client)
target_link_libraries(grass-site-sweep-client PRIVATE grass-gis grass-vect32)
add_dependencies(grass-site-sweep-client grass-s-sweep)
target_folder(grass-site-sweep-client "Sites")

add_executable(grass-s-delaunay delaunay.cpp)
target_link_libraries(grass-s-delaunay PRIVATE
    grass-site-sweep-client grass-vector-coordinate-output grass-vect32 grass-dig-atts grass-gis)
set_target_properties(grass-s-delaunay PROPERTIES
    OUTPUT_NAME s.delaunay
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-delaunay "Sites")

add_library(grass-site-voronoi STATIC voronoi_geometry.cpp)
target_link_libraries(grass-site-voronoi PRIVATE grass-vect32)
target_folder(grass-site-voronoi "Sites")

add_executable(grass-s-voronoi voronoi.cpp)
target_link_libraries(grass-s-voronoi PRIVATE
    grass-site-voronoi grass-site-sweep-client grass-vector-coordinate-output
    grass-vect32 grass-dig-atts grass-gis)
set_target_properties(grass-s-voronoi PROPERTIES
    OUTPUT_NAME s.voronoi
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-voronoi "Sites")
