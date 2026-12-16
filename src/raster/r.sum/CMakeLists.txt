add_executable(grass-r-sum main.cpp)
target_link_libraries(grass-r-sum PRIVATE grass-gis)
set_target_properties(grass-r-sum PROPERTIES
    OUTPUT_NAME r.sum
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-sum "Raster")
