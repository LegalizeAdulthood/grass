add_executable(grass-r-in-mat main.cpp)
target_link_libraries(grass-r-in-mat PRIVATE grass-gis)
set_target_properties(grass-r-in-mat PROPERTIES
    OUTPUT_NAME r.in.mat
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-mat "Raster")
