add_executable(grass-r-out-ppm3 main.cpp)
target_include_directories(grass-r-out-ppm3 PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-out-ppm3 PRIVATE grass-gis)
set_target_properties(grass-r-out-ppm3 PROPERTIES
    OUTPUT_NAME r.out.ppm3
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-ppm3 "Raster")
