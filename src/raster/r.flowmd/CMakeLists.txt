add_executable(grass-r-flowmd rflow5f_1.cpp)
target_link_libraries(grass-r-flowmd PRIVATE grass-gis grass-vect32 grass-bitmap grass-linkm grass-dig-atts)
set_target_properties(grass-r-flowmd PROPERTIES
    OUTPUT_NAME r.flowmd
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-flowmd "Raster")
