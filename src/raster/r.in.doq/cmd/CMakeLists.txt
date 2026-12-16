add_executable(grass-r-in-doq main.cpp gethead.cpp get_newhead.cpp)
target_include_directories(grass-r-in-doq PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-in-doq PRIVATE grass-gis)
set_target_properties(grass-r-in-doq PROPERTIES
    OUTPUT_NAME r.in.doq
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-doq "Raster")
