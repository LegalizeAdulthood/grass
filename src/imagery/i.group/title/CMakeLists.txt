add_executable(grass-imagery-group-title main.cpp)
target_link_libraries(grass-imagery-group-title PRIVATE grass-imagery grass-vask grass-gis)
set_target_properties(grass-imagery-group-title PROPERTIES
    OUTPUT_NAME title
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/imagery$<0:>")
target_folder(grass-imagery-group-title "Imagery/Groups")
