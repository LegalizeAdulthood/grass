add_library(grass-dlg-export-layout STATIC
    area_one.cpp
    shuffle_dots.cpp
    struct_swap.cpp
    write_nodes.cpp
    write.cpp
)
target_include_directories(grass-dlg-export-layout
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}"
    PRIVATE "${PROJECT_BINARY_DIR}/include" "${PROJECT_SOURCE_DIR}/src/include/vect")
target_link_libraries(grass-dlg-export-layout PRIVATE grass-gis grass-vect32 grass-dlg)
target_folder(grass-dlg-export-layout "Vector")

add_executable(grass-v-out-dlg
    v.export_dlg.cpp
    write_lines.cpp
    write_areas.cpp
    write_head.cpp
)
target_include_directories(grass-v-out-dlg PRIVATE
    "${PROJECT_BINARY_DIR}/include" "${PROJECT_SOURCE_DIR}/src/include/vect")
target_link_libraries(grass-v-out-dlg PRIVATE
    grass-dlg-export-layout grass-gis grass-vect32 grass-dig-atts grass-ibtree grass-dlg)
set_target_properties(grass-v-out-dlg PROPERTIES
    OUTPUT_NAME v.out.dlg
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-dlg "Vector")

grass_install_commands(vector-dlg grass-v-out-dlg)
