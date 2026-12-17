add_executable(grass-imagery-edit-group main.cpp)
target_link_libraries(grass-imagery-edit-group PRIVATE grass-imagery grass-vask grass-gis)
set_target_properties(grass-imagery-edit-group PROPERTIES
    OUTPUT_NAME editgroup
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/imagery$<0:>")
target_folder(grass-imagery-edit-group "Imagery/Groups")
