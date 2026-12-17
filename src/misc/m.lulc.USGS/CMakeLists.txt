add_executable(grass-m-lulc-usgs main.cpp)
target_link_libraries(grass-m-lulc-usgs PRIVATE grass-gis)
set_target_properties(grass-m-lulc-usgs PROPERTIES
    OUTPUT_NAME m.lulc.USGS
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-lulc-usgs "Miscellaneous")
