add_library(grass-imagery-mixture STATIC subcluster.cpp invert.cpp)
target_link_libraries(grass-imagery-mixture PRIVATE grass-imagery grass-gmath grass-gis)
target_folder(grass-imagery-mixture "Imagery")

add_executable(grass-i-gensigset main.cpp get_train.cpp parse.cpp read_data.cpp write_sig.cpp)
target_link_libraries(grass-i-gensigset PRIVATE
    grass-imagery-mixture grass-imagery-training grass-imagery grass-gis)
set_target_properties(grass-i-gensigset PROPERTIES
    OUTPUT_NAME i.gensigset
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-gensigset "Imagery")
