add_executable(grass-r-quant main.cpp read_rules.cpp)
target_include_directories(grass-r-quant PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-quant PRIVATE grass-gis)
set_target_properties(grass-r-quant PROPERTIES
    OUTPUT_NAME r.quant
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-quant "Raster")
