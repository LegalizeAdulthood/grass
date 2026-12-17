add_library(grass-vector-control-point-display STATIC
    equ.cpp drawvect.cpp plot1.cpp plot2.cpp setup.cpp use_plot1.cpp)
target_link_libraries(grass-vector-control-point-display PRIVATE
    grass-rectify-control-points grass-imagery grass-d grass-display
    grass-raster grass-vect32 grass-gis)
target_folder(grass-vector-control-point-display "Imagery")

target_include_directories(grass-vector-control-point-display PRIVATE
    "${PROJECT_SOURCE_DIR}/src/imagery/private")

add_executable(grass-i-vpoints
    main.cpp ask.cpp ask_mag.cpp analyze.cpp call.cpp
    cell.cpp cellhd.cpp conv.cpp colors.cpp curses.cpp
    debug.cpp digit.cpp dot.cpp drawcell.cpp driver.cpp
    find.cpp graphics.cpp group.cpp input.cpp mark.cpp
    mouse.cpp points.cpp target.cpp title.cpp view.cpp
    where.cpp zoom.cpp zoom_box.cpp zoom_pnt.cpp)
target_include_directories(grass-i-vpoints PRIVATE "${PROJECT_SOURCE_DIR}/src/imagery/private")
target_link_libraries(grass-i-vpoints PRIVATE
    grass-vector-control-point-display grass-rectify-control-points
    grass-imagery grass-d grass-display grass-raster grass-vect32
    grass-gis grass-vask grass-gmath)
set_target_properties(grass-i-vpoints PROPERTIES
    OUTPUT_NAME i.vpoints
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-vpoints "Imagery")
