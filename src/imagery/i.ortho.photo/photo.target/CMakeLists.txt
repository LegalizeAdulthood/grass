add_executable(grass-photo-target main.cpp ask_target.cpp)
target_link_libraries(grass-photo-target PRIVATE grass-imagery grass-vask grass-gis)
set_target_properties(grass-photo-target PROPERTIES
    OUTPUT_NAME photo.target
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/imagery$<0:>")
target_folder(grass-photo-target "Imagery/Orthophoto")
