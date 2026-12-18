add_executable(grass-r-rvi-prediction main.cpp)
target_link_libraries(grass-r-rvi-prediction PRIVATE grass-rvi-model grass-gis)
set_target_properties(grass-r-rvi-prediction PROPERTIES
    OUTPUT_NAME r.rvi.prediction
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-rvi-prediction "Contributed")

grass_install_commands(contributed-raster grass-r-rvi-prediction)
