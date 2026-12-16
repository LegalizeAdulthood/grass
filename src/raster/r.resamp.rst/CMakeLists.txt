add_executable(grass-r-resamp-rst main.cpp)
target_link_libraries(grass-r-resamp-rst PRIVATE grass-rst-interp-float)
set_target_properties(grass-r-resamp-rst PROPERTIES
    OUTPUT_NAME r.resamp.rst
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-resamp-rst "Raster")
