add_executable(grass-i-tape-mss-header
    main.cpp annotation.cpp header.cpp read_tape.cpp
    rec_type.cpp tape_dir.cpp tape_vol.cpp)
target_link_libraries(grass-i-tape-mss-header PRIVATE grass-imagery grass-gis)
set_target_properties(grass-i-tape-mss-header PROPERTIES
    OUTPUT_NAME i.tape.mss.h
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-tape-mss-header "Imagery/Tape")
