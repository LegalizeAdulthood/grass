add_executable(grass-r-poly main.cpp bound.cpp io.cpp)
target_link_libraries(grass-r-poly PRIVATE grass-gis grass-vect32 grass-dig-atts)
set_target_properties(grass-r-poly PROPERTIES
    OUTPUT_NAME r.poly
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-poly "Raster")
