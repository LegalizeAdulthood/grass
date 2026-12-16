add_executable(grass-v-out-dxf v.out.dxf.cpp)
target_link_libraries(grass-v-out-dxf PRIVATE grass-vect32 grass-dig-atts grass-gis)
set_target_properties(grass-v-out-dxf PROPERTIES
    OUTPUT_NAME v.out.dxf
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-out-dxf "Vector")
