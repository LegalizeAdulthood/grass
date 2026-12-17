add_executable(grass-photo-init main.cpp mod_info.cpp)
target_link_libraries(grass-photo-init PRIVATE grass-orthophoto-files grass-imagery grass-vask grass-gis)
set_target_properties(grass-photo-init PROPERTIES
    OUTPUT_NAME photo.init
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/imagery$<0:>")
target_folder(grass-photo-init "Imagery/Orthophoto")
