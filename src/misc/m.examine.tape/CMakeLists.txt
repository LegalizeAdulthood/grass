add_executable(grass-m-examine-tape main.cpp ask.cpp yes.cpp counter.cpp)
target_link_libraries(grass-m-examine-tape PRIVATE grass-imagery)
set_target_properties(grass-m-examine-tape PROPERTIES
    OUTPUT_NAME m.examine.tape
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-m-examine-tape "Miscellaneous")
