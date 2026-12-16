add_executable(grass-r-in-bin main.cpp)
target_include_directories(grass-r-in-bin PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-in-bin PRIVATE grass-gis)
set_target_properties(grass-r-in-bin PROPERTIES
    OUTPUT_NAME r.in.bin
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-bin "Raster")
