add_library(grass-tm-fast-header STATIC fast_header.cpp)
target_include_directories(grass-tm-fast-header PUBLIC .)
target_link_libraries(grass-tm-fast-header PUBLIC grass-imagery)
target_folder(grass-tm-fast-header "Imagery/Tape")
