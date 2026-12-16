add_executable(grass-r-out-bin main.cpp tif_swab.cpp)
target_include_directories(grass-r-out-bin PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-out-bin PRIVATE grass-gis)
set_target_properties(grass-r-out-bin PROPERTIES
    OUTPUT_NAME r.out.bin
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-bin "Raster")
