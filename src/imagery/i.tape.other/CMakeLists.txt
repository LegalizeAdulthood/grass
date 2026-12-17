add_executable(grass-i-tape-other main.cpp ask_format.cpp ask_window.cpp extract.cpp)
target_link_libraries(grass-i-tape-other PRIVATE grass-imagery grass-vask grass-gis)
set_target_properties(grass-i-tape-other PROPERTIES
    OUTPUT_NAME i.tape.other
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-i-tape-other "Imagery/Tape")
