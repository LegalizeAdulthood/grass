add_library(grass-imagery-class-statistics STATIC
    statistics.cpp band_files.cpp readbands.cpp)
target_link_libraries(grass-imagery-class-statistics PRIVATE
    grass-imagery grass-gis grass-vask)
target_folder(grass-imagery-class-statistics "Imagery")
