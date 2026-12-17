add_executable(grass-i-tape-mss
    main.cpp annotation.cpp ask_info.cpp ask_window.cpp extract.cpp header.cpp
    mount_tape.cpp put_row.cpp read_tape.cpp tape_dir.cpp tape_vol.cpp tapename.cpp)
target_link_libraries(grass-i-tape-mss PRIVATE grass-imagery grass-vask grass-gis)
set_target_properties(grass-i-tape-mss PROPERTIES
    OUTPUT_NAME i.tape.mss
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-tape-mss "Imagery/Tape")
