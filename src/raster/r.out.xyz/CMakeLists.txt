add_executable(grass-r-out-xyz main.cpp)
target_link_libraries(grass-r-out-xyz PRIVATE grass-gis)
set_target_properties(grass-r-out-xyz PROPERTIES
    OUTPUT_NAME r.out.xyz
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-out-xyz "Raster")
