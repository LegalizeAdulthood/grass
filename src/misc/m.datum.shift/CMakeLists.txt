add_executable(grass-m-datum-shift main.cpp dat.cpp)
target_link_libraries(grass-m-datum-shift PRIVATE grass-coorcnv grass-geocentric-options grass-gis)
set_target_properties(grass-m-datum-shift PROPERTIES
    OUTPUT_NAME m.datum.shift
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-datum-shift "Miscellaneous")
