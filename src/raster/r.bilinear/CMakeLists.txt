add_executable(grass-r-bilinear main.cpp)
target_link_libraries(grass-r-bilinear PRIVATE grass-gis)
set_target_properties(grass-r-bilinear PROPERTIES
    OUTPUT_NAME r.bilinear
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-bilinear "Raster")
