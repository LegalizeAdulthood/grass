add_library(grass-imagery-median-cut STATIC median.cpp)
target_include_directories(grass-imagery-median-cut PUBLIC .)
target_folder(grass-imagery-median-cut "Imagery")
