add_executable(grass-r-random-cells main.cpp flag.cpp gasdev.cpp indep.cpp init.cpp random.cpp)
target_link_libraries(grass-r-random-cells PRIVATE grass-gis)
set_target_properties(grass-r-random-cells PROPERTIES
    OUTPUT_NAME r.random.cells
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-random-cells "Raster")
