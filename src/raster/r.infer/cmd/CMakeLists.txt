add_executable(grass-r-infer
    infer.cpp
    compile.cpp
    run_maps.cpp)
target_link_libraries(grass-r-infer PRIVATE grass-gis grass-linkm)
set_target_properties(grass-r-infer PROPERTIES
    OUTPUT_NAME r.infer
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-infer "Raster")
