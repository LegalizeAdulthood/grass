add_executable(grass-photo-camera main.cpp mod_cam_info.cpp)
target_link_libraries(grass-photo-camera PRIVATE grass-orthophoto-files grass-imagery grass-vask grass-gis)
set_target_properties(grass-photo-camera PROPERTIES
    OUTPUT_NAME photo.camera
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/imagery$<0:>")
target_folder(grass-photo-camera "Imagery/Orthophoto")
