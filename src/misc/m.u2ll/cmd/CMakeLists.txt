add_executable(grass-m-u2ll main.cpp)
target_link_libraries(grass-m-u2ll PRIVATE grass-utm-stream)
set_target_properties(grass-m-u2ll PROPERTIES
    OUTPUT_NAME m.u2ll
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-u2ll "Miscellaneous")
