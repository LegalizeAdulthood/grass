add_executable(grass-imagery-group-colors main.cpp)
target_link_libraries(grass-imagery-group-colors PRIVATE grass-imagery grass-vask grass-gis)
set_target_properties(grass-imagery-group-colors PROPERTIES
    OUTPUT_NAME colors
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/imagery$<0:>")
target_folder(grass-imagery-group-colors "Imagery/Groups")
