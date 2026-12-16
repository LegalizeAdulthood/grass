add_executable(grass-r-rescale main.cpp get_range.cpp)
target_link_libraries(grass-r-rescale PRIVATE grass-r-reclass-rules grass-gis)
set_target_properties(grass-r-rescale PROPERTIES
    OUTPUT_NAME r.rescale
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-rescale "Raster")
