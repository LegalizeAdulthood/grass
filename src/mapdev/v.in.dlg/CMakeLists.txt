add_executable(grass-v-in-dlg
    v.in.dlg.cpp
    doit.cpp
    head_conv.cpp
    rw_bdig.cpp
    r_dlg_head.cpp
    dlg_to_dig.cpp
    pad.cpp
    read_write.cpp
)
target_include_directories(grass-v-in-dlg PRIVATE
    "${PROJECT_BINARY_DIR}/include" "${PROJECT_SOURCE_DIR}/src/include/vect")
target_link_libraries(grass-v-in-dlg PRIVATE
    grass-gis grass-vect32 grass-dig-atts grass-ibtree grass-dlg)
set_target_properties(grass-v-in-dlg PROPERTIES
    OUTPUT_NAME v.in.dlg
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-dlg "Vector")

grass_install_commands(vector-dlg grass-v-in-dlg)
