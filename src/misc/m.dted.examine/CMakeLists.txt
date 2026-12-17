add_executable(grass-m-dted-examine main.cpp tape.cpp)
target_link_libraries(grass-m-dted-examine PRIVATE grass-dted-records grass-imagery grass-gis)
set_target_properties(grass-m-dted-examine PROPERTIES
    OUTPUT_NAME m.dted.examine
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-dted-examine "Miscellaneous")
