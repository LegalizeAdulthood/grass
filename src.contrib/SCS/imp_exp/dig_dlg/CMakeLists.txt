add_executable(grass-v-out-dlg-scs
    v.exp_dlg.cpp
    write_head.cpp
    write_areas.cpp
    write_lines.cpp)
target_link_libraries(grass-v-out-dlg-scs PRIVATE
    grass-dlg-export-layout grass-scs-export-projection grass-vect32 grass-gis)
set_target_properties(grass-v-out-dlg-scs PROPERTIES
    OUTPUT_NAME v.out.dlg.scs
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-dlg-scs "Vector")

grass_install_commands(vector-interchange grass-v-out-dlg-scs)
