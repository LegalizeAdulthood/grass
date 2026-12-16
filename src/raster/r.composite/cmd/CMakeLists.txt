add_executable(grass-r-composite main.cpp)
target_link_libraries(grass-r-composite PRIVATE grass-gis)
set_target_properties(grass-r-composite PROPERTIES
    OUTPUT_NAME r.composite
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-composite "Raster")
