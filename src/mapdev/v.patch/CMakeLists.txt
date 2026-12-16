add_executable(grass-v-patch patch.cpp)
target_link_libraries(grass-v-patch PRIVATE grass-vect32 grass-dig-atts grass-gis)
set_target_properties(grass-v-patch PROPERTIES
    OUTPUT_NAME v.patch
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-patch "Vector")
