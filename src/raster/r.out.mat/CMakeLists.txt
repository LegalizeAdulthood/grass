add_executable(grass-r-out-mat main.cpp)
target_link_libraries(grass-r-out-mat PRIVATE grass-gis)
set_target_properties(grass-r-out-mat PROPERTIES
    OUTPUT_NAME r.out.mat
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-mat "Raster")
