add_executable(grass-i-tape-spot
    main.cpp ask_window.cpp bil.cpp bsq.cpp find_row.cpp header.cpp mnt_tape.cpp mnt_vol.cpp
    number.cpp para_read.cpp put_image.cpp put_row.cpp read_tape.cpp rec_type.cpp
    tape_item.cpp tape_name.cpp text_rec.cpp unmnt_tape.cpp)
target_link_libraries(grass-i-tape-spot PRIVATE grass-imagery grass-vask grass-gis)
set_target_properties(grass-i-tape-spot PROPERTIES
    OUTPUT_NAME i.tape.spot
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-tape-spot "Imagery/Tape")
