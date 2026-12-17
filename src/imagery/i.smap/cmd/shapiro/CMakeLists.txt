add_executable(grass-i-smap
    main.cpp closefiles.cpp history.cpp labels.cpp opencell.cpp openfiles.cpp
    parse.cpp read_sig.cpp write_img.cpp)
target_link_libraries(grass-i-smap PRIVATE grass-imagery-smap grass-imagery grass-gis)
set_target_properties(grass-i-smap PROPERTIES
    OUTPUT_NAME i.smap
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-smap "Imagery")
