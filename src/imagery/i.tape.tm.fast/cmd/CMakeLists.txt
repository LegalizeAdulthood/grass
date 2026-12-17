add_executable(grass-i-tape-tm-fast main.cpp)
target_link_libraries(grass-i-tape-tm-fast PRIVATE grass-tm-fast-header grass-gis)
set_target_properties(grass-i-tape-tm-fast PROPERTIES
    OUTPUT_NAME i.tape.tm.fast
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-tape-tm-fast "Imagery/Tape")
