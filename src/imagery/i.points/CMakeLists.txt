add_library(grass-imagery-control-point-state STATIC
    equ.cpp target.cpp group.cpp)
target_link_libraries(grass-imagery-control-point-state PRIVATE grass-imagery grass-gis)
target_folder(grass-imagery-control-point-state "Imagery")

add_library(grass-imagery-control-point-display STATIC
    cellhd.cpp colors.cpp conv.cpp dot.cpp drawcell.cpp
    graphics.cpp mouse.cpp points.cpp title.cpp view.cpp)
target_link_libraries(grass-imagery-control-point-display PRIVATE
    grass-imagery grass-d grass-display grass-raster grass-gis grass-vask)
target_folder(grass-imagery-control-point-display "Imagery")

target_include_directories(grass-imagery-control-point-display PRIVATE
    "${PROJECT_SOURCE_DIR}/src/imagery/private")
target_include_directories(grass-imagery-control-point-state PRIVATE
    "${PROJECT_SOURCE_DIR}/src/imagery/private")

include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-i-points
    main.cpp ask.cpp ask_mag.cpp analyze.cpp call.cpp
    cell.cpp curses.cpp debug.cpp digit.cpp driver.cpp
    find.cpp input.cpp mark.cpp where.cpp zoom.cpp
    zoom_box.cpp zoom_pnt.cpp)
target_process_features(grass-i-points)
target_include_directories(grass-i-points PRIVATE "${PROJECT_SOURCE_DIR}/src/imagery/private")
target_link_libraries(grass-i-points PRIVATE
    grass-imagery-control-point-state grass-imagery-control-point-display
    grass-imagery grass-d grass-display grass-raster grass-gis grass-vask grass-gmath)
set_target_properties(grass-i-points PROPERTIES
    OUTPUT_NAME i.points
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-points "Imagery")
