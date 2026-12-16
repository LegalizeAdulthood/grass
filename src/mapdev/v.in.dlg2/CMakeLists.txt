add_subdirectory(dlg_bdlg)

add_subdirectory(bdlg_dig)

include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-v-in-dlg2 v.in.dlg.cpp)
target_process_features(grass-v-in-dlg2)
target_link_libraries(grass-v-in-dlg2 PRIVATE grass-gis)
add_dependencies(grass-v-in-dlg2 grass-v-a-b-dlg grass-v-dlg-to-digit)
set_target_properties(grass-v-in-dlg2 PROPERTIES
    OUTPUT_NAME v.in.dlg2
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-dlg2 "Vector")
