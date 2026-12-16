add_executable(grass-r-covar main.cpp)
target_link_libraries(grass-r-covar PRIVATE grass-gis)
set_target_properties(grass-r-covar PROPERTIES
    OUTPUT_NAME r.covar
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-covar "Raster")
