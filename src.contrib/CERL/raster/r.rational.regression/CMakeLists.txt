add_executable(grass-r-rational-regression main.cpp)
target_link_libraries(grass-r-rational-regression PRIVATE grass-cerl-regression grass-gis)
set_target_properties(grass-r-rational-regression PROPERTIES
    OUTPUT_NAME r.rational.regression
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-rational-regression "Contributed")

grass_install_commands(contributed-raster grass-r-rational-regression)
