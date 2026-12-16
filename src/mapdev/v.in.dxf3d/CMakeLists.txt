add_executable(grass-v-in-dxf3d main.cpp)
target_link_libraries(grass-v-in-dxf3d PRIVATE grass-gis)
set_target_properties(grass-v-in-dxf3d PROPERTIES
    OUTPUT_NAME v.in.dxf3d
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-dxf3d "Vector")

set(dxf_script "${PROJECT_BINARY_DIR}/scripts/v.in.dxf3d.sh")
configure_file(v.in.dxf3d.sh "${dxf_script}" @ONLY NEWLINE_STYLE UNIX
    FILE_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ
                     GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)
