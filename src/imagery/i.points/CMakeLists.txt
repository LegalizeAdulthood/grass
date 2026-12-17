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
