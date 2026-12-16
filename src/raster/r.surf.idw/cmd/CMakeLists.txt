add_executable(grass-r-surf-idw main.cpp dist.cpp ll.cpp)
target_link_libraries(grass-r-surf-idw PRIVATE grass-gis)
set_target_properties(grass-r-surf-idw PROPERTIES
    OUTPUT_NAME r.surf.idw
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-surf-idw "Raster")
