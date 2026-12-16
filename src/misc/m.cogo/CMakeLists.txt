add_executable(grass-m-cogo main.cpp)
target_link_libraries(grass-m-cogo PRIVATE grass-gis)
set_target_properties(grass-m-cogo PROPERTIES
    OUTPUT_NAME m.cogo
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-cogo "Miscellaneous")
