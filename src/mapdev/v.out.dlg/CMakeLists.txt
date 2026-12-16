add_executable(grass-v-out-dlg
    v.export_dlg.cpp
    area_one.cpp
    shuffle_dots.cpp
    struct_swap.cpp
    write_lines.cpp
    write_areas.cpp
    write_nodes.cpp
    write_head.cpp
    write.cpp
)
target_include_directories(grass-v-out-dlg PRIVATE
    "${PROJECT_BINARY_DIR}/include" "${PROJECT_SOURCE_DIR}/src/include/vect")
target_link_libraries(grass-v-out-dlg PRIVATE
    grass-gis grass-vect32 grass-dig-atts grass-ibtree grass-dlg)
set_target_properties(grass-v-out-dlg PROPERTIES
    OUTPUT_NAME v.out.dlg
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-dlg "Vector")
