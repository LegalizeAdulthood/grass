add_executable(grass-r-in-miads main.cpp proces.cpp)
target_link_libraries(grass-r-in-miads PRIVATE grass-coorcnv grass-gis)
set_target_properties(grass-r-in-miads PROPERTIES
    OUTPUT_NAME r.in.miads
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-miads "Raster/Contributed")

grass_install_commands(contributed-raster grass-r-in-miads)
