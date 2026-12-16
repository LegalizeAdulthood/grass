add_executable(grass-r-grow2 main.cpp)
target_link_libraries(grass-r-grow2 PRIVATE grass-gis)
set_target_properties(grass-r-grow2 PROPERTIES
    OUTPUT_NAME r.grow2
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-grow2 "Raster")
