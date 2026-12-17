add_executable(grass-m-region-ll main.cpp)
target_link_libraries(grass-m-region-ll PRIVATE grass-coorcnv grass-geocentric-options grass-gis)
set_target_properties(grass-m-region-ll PROPERTIES
    OUTPUT_NAME m.region.ll
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-region-ll "Miscellaneous")
