add_subdirectory(training)

add_library(grass-imagery-erdas STATIC erdas.cpp)
target_include_directories(grass-imagery-erdas PUBLIC .)
target_folder(grass-imagery-erdas "Imagery")
