add_library(grass-imagery-training STATIC
    closefiles.cpp labels.cpp lookup_class.cpp opencell.cpp openfiles.cpp read_train.cpp)
target_link_libraries(grass-imagery-training PRIVATE grass-imagery grass-gis)
target_include_directories(grass-imagery-training PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-imagery-training "Imagery")
