include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-in-dlg-scs v.in.dlg.cpp)
target_process_features(grass-v-in-dlg-scs)
target_link_libraries(grass-v-in-dlg-scs PRIVATE grass-gis)
add_dependencies(grass-v-in-dlg-scs grass-v-a-b-dlg-scs grass-v-dlg-to-digit)
set_target_properties(grass-v-in-dlg-scs PROPERTIES
    OUTPUT_NAME v.in.dlg.scs
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-dlg-scs "Contributed")

grass_install_commands(contributed-utilities grass-v-in-dlg-scs)
