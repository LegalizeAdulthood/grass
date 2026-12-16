add_executable(grass-v-dlg-to-digit head_conv.cpp main.cpp rw_bdig.cpp)
target_link_libraries(grass-v-dlg-to-digit PRIVATE
    grass-dlg grass-vect32 grass-gis grass-dig-atts)
set_target_properties(grass-v-dlg-to-digit PROPERTIES
    OUTPUT_NAME v.dlg.to.digit
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
target_folder(grass-v-dlg-to-digit "Vector")
