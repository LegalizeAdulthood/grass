add_executable(grass-r-distance main.cpp parse.cpp edges.cpp report.cpp distance.cpp labels.cpp)
target_link_libraries(grass-r-distance PRIVATE grass-gis)
set_target_properties(grass-r-distance PROPERTIES
    OUTPUT_NAME r.distance
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-distance "Raster/Contributed")

grass_install_commands(contributed-raster grass-r-distance)
