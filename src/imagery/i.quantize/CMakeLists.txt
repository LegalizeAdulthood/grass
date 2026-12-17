add_library(grass-imagery-median-cut STATIC median.cpp)
target_include_directories(grass-imagery-median-cut PUBLIC .)
target_folder(grass-imagery-median-cut "Imagery")

add_executable(grass-i-quantize main.cpp)
target_link_libraries(grass-i-quantize PRIVATE
    grass-imagery-median-cut grass-imagery grass-vask grass-gis)
target_include_directories(grass-i-quantize PRIVATE ../private)
set_target_properties(grass-i-quantize PROPERTIES
    OUTPUT_NAME i.quantize
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-quantize "Imagery")
