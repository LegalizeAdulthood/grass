add_executable(grass-r-grow main.cpp)
target_link_libraries(grass-r-grow PRIVATE grass-gis)
set_target_properties(grass-r-grow PROPERTIES
    OUTPUT_NAME r.grow
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-grow "Raster")
