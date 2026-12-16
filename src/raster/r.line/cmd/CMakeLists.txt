add_executable(grass-r-line main.cpp extr_lines.cpp io.cpp)
target_link_libraries(grass-r-line PRIVATE grass-gis grass-vect32 grass-dig-atts)
set_target_properties(grass-r-line PROPERTIES
    OUTPUT_NAME r.line
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-line "Raster")
