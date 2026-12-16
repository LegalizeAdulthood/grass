add_executable(grass-r-cats main.cpp cats.cpp)
target_link_libraries(grass-r-cats PRIVATE grass-gis)
set_target_properties(grass-r-cats PROPERTIES
    OUTPUT_NAME r.cats
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-cats "Raster")
