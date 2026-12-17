add_executable(grass-photo-elev main.cpp)
target_link_libraries(grass-photo-elev PRIVATE grass-orthophoto-files grass-imagery grass-vask grass-gis)
set_target_properties(grass-photo-elev PROPERTIES
    OUTPUT_NAME photo.elev
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/imagery$<0:>")
target_folder(grass-photo-elev "Imagery/Orthophoto")
