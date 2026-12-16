add_executable(grass-r-to-sites main.cpp)
target_link_libraries(grass-r-to-sites PRIVATE grass-gis)
set_target_properties(grass-r-to-sites PROPERTIES
    OUTPUT_NAME r.to.sites
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-to-sites "Raster")
