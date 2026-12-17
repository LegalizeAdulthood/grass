add_executable(grass-m-ipf main.cpp elimzero.cpp ipf.cpp)
target_link_libraries(grass-m-ipf PRIVATE grass-gis)
set_target_properties(grass-m-ipf PROPERTIES
    OUTPUT_NAME m.ipf
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-ipf "Miscellaneous")
