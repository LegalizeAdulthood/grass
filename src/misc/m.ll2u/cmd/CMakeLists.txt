add_executable(grass-m-ll2u main.cpp)
target_link_libraries(grass-m-ll2u PRIVATE grass-utm-stream)
set_target_properties(grass-m-ll2u PROPERTIES
    OUTPUT_NAME m.ll2u
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-ll2u "Miscellaneous")
