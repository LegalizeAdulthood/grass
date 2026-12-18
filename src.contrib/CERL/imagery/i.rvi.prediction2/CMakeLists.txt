add_library(grass-rvi-model STATIC model.cpp)
target_include_directories(grass-rvi-model PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(grass-rvi-model PRIVATE grass-gis)
target_folder(grass-rvi-model "Contributed")

add_executable(grass-i-rvi-prediction main.cpp)
target_link_libraries(grass-i-rvi-prediction PRIVATE grass-rvi-model grass-gis)
set_target_properties(grass-i-rvi-prediction PROPERTIES
    OUTPUT_NAME i.rvi.prediction
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-i-rvi-prediction "Contributed")

grass_install_commands(contributed-raster grass-i-rvi-prediction)
