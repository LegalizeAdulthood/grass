add_executable(grass-m-lulc-read main.cpp header.cpp)
target_link_libraries(grass-m-lulc-read PRIVATE grass-gis)
set_target_properties(grass-m-lulc-read PROPERTIES
    OUTPUT_NAME m.lulc.read
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-lulc-read "Miscellaneous")
