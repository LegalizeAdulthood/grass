add_executable(grass-photo-2image
    main.cpp ask.cpp ask_mag.cpp analyze.cpp call.cpp
    cell.cpp cellhd.cpp colors.cpp conv.cpp curses.cpp
    dot.cpp drawcell.cpp drawcam.cpp driver.cpp equ.cpp
    find.cpp graphics.cpp group.cpp input.cpp mark.cpp
    mouse.cpp points.cpp target.cpp title.cpp view.cpp
    where.cpp zoom.cpp zoom_box.cpp zoom_pnt.cpp use_camera.cpp)
target_include_directories(grass-photo-2image PRIVATE "${PROJECT_SOURCE_DIR}/src/imagery/private")
target_link_libraries(grass-photo-2image PRIVATE
    grass-orthophoto-files grass-orthophoto-transform
    grass-imagery grass-d grass-display grass-raster grass-gis grass-vask grass-gmath)
set_target_properties(grass-photo-2image PROPERTIES
    OUTPUT_NAME photo.2image
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/imagery$<0:>")
target_folder(grass-photo-2image "Imagery")
