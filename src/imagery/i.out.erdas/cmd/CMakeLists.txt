add_executable(grass-i-out-erdas main.cpp)
target_link_libraries(grass-i-out-erdas PRIVATE grass-imagery-erdas grass-gis)
set_target_properties(grass-i-out-erdas PROPERTIES
    OUTPUT_NAME i.out.erdas
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-out-erdas "Imagery")
