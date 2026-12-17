add_library(grass-imagery-mixture STATIC subcluster.cpp invert.cpp)
target_link_libraries(grass-imagery-mixture PRIVATE grass-imagery grass-gmath grass-gis)
target_folder(grass-imagery-mixture "Imagery")
