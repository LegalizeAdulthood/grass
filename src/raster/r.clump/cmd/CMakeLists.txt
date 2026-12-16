add_executable(grass-r-clump main.cpp clump.cpp)
target_link_libraries(grass-r-clump PRIVATE grass-gis)
set_target_properties(grass-r-clump PROPERTIES
    OUTPUT_NAME r.clump
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-clump "Raster")
