add_executable(grass-r-linear-regression main.cpp)
target_link_libraries(grass-r-linear-regression PRIVATE grass-cerl-regression grass-gis)
set_target_properties(grass-r-linear-regression PROPERTIES
    OUTPUT_NAME r.linear.regression
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-linear-regression "Contributed")

grass_install_commands(contributed-raster grass-r-linear-regression)
