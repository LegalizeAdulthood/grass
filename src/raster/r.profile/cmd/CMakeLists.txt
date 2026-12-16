add_executable(grass-r-profile main.cpp read_rast.cpp)
target_link_libraries(grass-r-profile PRIVATE grass-gis)
set_target_properties(grass-r-profile PROPERTIES
    OUTPUT_NAME r.profile
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-profile "Raster")
