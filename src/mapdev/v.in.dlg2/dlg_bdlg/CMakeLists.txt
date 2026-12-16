add_executable(grass-v-a-b-dlg
    a_b_main.cpp a_b_dlg.cpp bound_box.cpp pad.cpp read_write.cpp
    r_dlg_head.cpp w_bdlg_hd.cpp)
add_executable(grass-v-b-a-dlg
    b_a_main.cpp b_a_dlg.cpp b_a_head.cpp pad.cpp read_write.cpp)

target_link_libraries(grass-v-a-b-dlg PRIVATE grass-dlg)
set_target_properties(grass-v-a-b-dlg PROPERTIES OUTPUT_NAME v.a.b.dlg)
set_target_properties(grass-v-b-a-dlg PROPERTIES OUTPUT_NAME v.b.a.dlg)
foreach(target IN ITEMS grass-v-a-b-dlg grass-v-b-a-dlg)
    set_target_properties("${target}" PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
    target_folder("${target}" "Vector")
endforeach()
