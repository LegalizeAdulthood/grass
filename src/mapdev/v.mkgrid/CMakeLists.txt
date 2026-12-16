add_library(grass-vector-grid STATIC write_grid.cpp grid_atts.cpp)
target_link_libraries(grass-vector-grid PRIVATE grass-vect32 grass-dig-atts grass-gis)
target_folder(grass-vector-grid "Vector")

include("${PROJECT_SOURCE_DIR}/src/mapdev/private/VectorInterchange.cmake")
add_executable(grass-v-mkgrid mkgrid_cmd.cpp)
target_vector_interchange(grass-v-mkgrid)
target_link_libraries(grass-v-mkgrid PRIVATE grass-vector-grid)
add_dependencies(grass-v-mkgrid grass-v-support)
set_target_properties(grass-v-mkgrid PROPERTIES
    OUTPUT_NAME v.mkgrid
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-mkgrid "Vector")

add_executable(grass-v-mkgrid-inter mkgrid_inter.cpp ask_for.cpp)
target_link_libraries(grass-v-mkgrid-inter PRIVATE grass-vector-grid grass-gis)
set_target_properties(grass-v-mkgrid-inter PROPERTIES
    OUTPUT_NAME v.mkgrid
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-v-mkgrid-inter "Vector")
