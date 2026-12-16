add_executable(grass-r-out-ppm main.cpp)
target_include_directories(grass-r-out-ppm PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-out-ppm PRIVATE grass-gis)
set_target_properties(grass-r-out-ppm PROPERTIES
    OUTPUT_NAME r.out.ppm
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-ppm "Raster")
