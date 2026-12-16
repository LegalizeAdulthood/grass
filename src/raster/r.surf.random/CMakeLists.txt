add_executable(grass-r-surf-random main.cpp randsurf.cpp)
target_link_libraries(grass-r-surf-random PRIVATE grass-gis grass-gmath)
set_target_properties(grass-r-surf-random PROPERTIES
    OUTPUT_NAME r.surf.random
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-surf-random "Raster")
