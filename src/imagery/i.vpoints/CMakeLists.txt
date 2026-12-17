add_library(grass-vector-control-point-display STATIC
    equ.cpp drawvect.cpp plot1.cpp plot2.cpp setup.cpp use_plot1.cpp)
target_link_libraries(grass-vector-control-point-display PRIVATE
    grass-rectify-control-points grass-imagery grass-d grass-display
    grass-raster grass-vect32 grass-gis)
target_folder(grass-vector-control-point-display "Imagery")
