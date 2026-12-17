add_library(grass-imagery-smap STATIC
    decimate.cpp interp.cpp alpha_max.cpp solve.cpp eigen.cpp invert.cpp
    multialloc.cpp reg_util.cpp model.cpp read_block.cpp segment.cpp)
target_link_libraries(grass-imagery-smap PRIVATE grass-imagery grass-gmath grass-gis)
target_include_directories(grass-imagery-smap PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-imagery-smap "Imagery")
