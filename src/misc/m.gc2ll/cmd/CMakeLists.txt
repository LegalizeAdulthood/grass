add_executable(grass-m-gc2ll main.cpp)
target_link_libraries(grass-m-gc2ll PRIVATE grass-geocentric-options grass-coorcnv grass-gis)
set_target_properties(grass-m-gc2ll PROPERTIES
    OUTPUT_NAME m.gc2ll
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-gc2ll "Miscellaneous")
