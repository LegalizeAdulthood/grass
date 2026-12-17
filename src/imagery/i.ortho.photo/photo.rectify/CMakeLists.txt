add_executable(grass-photo-rectify main.cpp)
target_link_libraries(grass-photo-rectify PRIVATE grass-orthophoto-raster grass-imagery-rectify-menu grass-orthophoto-transform grass-orthophoto-files grass-imagery grass-gis)
set_target_properties(grass-photo-rectify PROPERTIES
    OUTPUT_NAME photo.rectify
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/imagery$<0:>")
target_folder(grass-photo-rectify "Imagery/Orthophoto")
