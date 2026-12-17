add_executable(grass-m-in-stf1-tape m.in.stf1.tp.cpp)
set_target_properties(grass-m-in-stf1-tape PROPERTIES
    OUTPUT_NAME m.in.stf1.tape
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-in-stf1-tape "Miscellaneous")
