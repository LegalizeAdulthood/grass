add_executable(grass-i-cca main.cpp matrix.cpp stats.cpp transform.cpp)
target_link_libraries(grass-i-cca PRIVATE grass-imagery grass-gmath grass-gis)
set_target_properties(grass-i-cca PROPERTIES
    OUTPUT_NAME i.cca
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-cca "Imagery")
