add_executable(grass-i-composite main.cpp)
target_link_libraries(grass-i-composite PRIVATE grass-imagery grass-vask grass-gis)
target_include_directories(grass-i-composite PRIVATE ../private)
set_target_properties(grass-i-composite PROPERTIES
    OUTPUT_NAME i.composite
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-composite "Imagery")
