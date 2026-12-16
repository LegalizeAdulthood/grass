add_executable(grass-r-out-tga main.cpp)
target_link_libraries(grass-r-out-tga PRIVATE grass-gis)
set_target_properties(grass-r-out-tga PROPERTIES
    OUTPUT_NAME r.out.tga
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-tga "Raster")
