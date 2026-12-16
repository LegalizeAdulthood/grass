add_executable(grass-r-texture main.cpp h_measure.cpp)
target_link_libraries(grass-r-texture PRIVATE grass-gis)
set_target_properties(grass-r-texture PROPERTIES
    OUTPUT_NAME r.texture
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-texture "Raster")
