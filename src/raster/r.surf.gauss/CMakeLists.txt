add_executable(grass-r-surf-gauss main.cpp gaussurf.cpp)
target_link_libraries(grass-r-surf-gauss PRIVATE grass-gis grass-gmath)
set_target_properties(grass-r-surf-gauss PROPERTIES
    OUTPUT_NAME r.surf.gauss
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-surf-gauss "Raster")
