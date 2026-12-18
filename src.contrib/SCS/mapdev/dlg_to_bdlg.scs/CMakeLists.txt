add_executable(grass-v-a-b-dlg-scs
    a_b_main.cpp a_b_dlg.cpp bound_box.cpp pad.cpp read_write.cpp
    r_dlg_head.cpp w_bdlg_hd.cpp)
target_link_libraries(grass-v-a-b-dlg-scs PRIVATE grass-gis)
set_target_properties(grass-v-a-b-dlg-scs PROPERTIES
    OUTPUT_NAME v.a.b.dlg.scs
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-v-a-b-dlg-scs "Contributed")

grass_install_commands(contributed-utilities grass-v-a-b-dlg-scs)
