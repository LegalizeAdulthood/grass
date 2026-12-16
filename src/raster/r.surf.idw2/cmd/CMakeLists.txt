add_executable(grass-r-surf-idw2 main.cpp read_cell.cpp)
target_link_libraries(grass-r-surf-idw2 PRIVATE grass-gis)
set_target_properties(grass-r-surf-idw2 PROPERTIES
    OUTPUT_NAME r.surf.idw2
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-surf-idw2 "Raster")
