add_library(grass-imagery-control-point-state STATIC
    equ.cpp target.cpp group.cpp)
target_link_libraries(grass-imagery-control-point-state PRIVATE grass-imagery grass-gis)
target_folder(grass-imagery-control-point-state "Imagery")
