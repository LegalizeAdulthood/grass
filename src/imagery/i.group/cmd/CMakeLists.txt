add_executable(grass-i-group main.cpp)
target_link_libraries(grass-i-group PRIVATE grass-imagery grass-gis)
set_target_properties(grass-i-group PROPERTIES
    OUTPUT_NAME i.group
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-group "Imagery")
