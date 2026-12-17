add_executable(grass-i-in-erdas main.cpp)
target_link_libraries(grass-i-in-erdas PRIVATE grass-imagery-erdas grass-gis)
set_target_properties(grass-i-in-erdas PROPERTIES
    OUTPUT_NAME i.in.erdas
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-in-erdas "Imagery")
