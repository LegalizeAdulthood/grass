add_executable(grass-m-ll2gc main.cpp)
target_link_libraries(grass-m-ll2gc PRIVATE grass-geocentric-options grass-coorcnv grass-gis)
set_target_properties(grass-m-ll2gc PROPERTIES
    OUTPUT_NAME m.ll2gc
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-ll2gc "Miscellaneous")
