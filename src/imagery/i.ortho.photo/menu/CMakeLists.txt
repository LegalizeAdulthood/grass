include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-i-ortho-photo menu.cpp)
target_link_libraries(grass-i-ortho-photo PRIVATE grass-imagery grass-gis)
target_process_features(grass-i-ortho-photo)
add_dependencies(grass-i-ortho-photo grass-i-group-inter
    grass-photo-target grass-photo-elev grass-photo-camera grass-photo-init grass-photo-rectify)
set_target_properties(grass-i-ortho-photo PROPERTIES
    OUTPUT_NAME i.ortho.photo
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-ortho-photo "Imagery/Orthophoto")
