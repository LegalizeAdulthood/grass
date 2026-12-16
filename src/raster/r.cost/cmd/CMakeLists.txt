add_executable(grass-r-cost main.cpp btree.cpp memory.cpp)
target_include_directories(grass-r-cost PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-cost PRIVATE grass-gis grass-segment)
set_target_properties(grass-r-cost PROPERTIES
    OUTPUT_NAME r.cost
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-cost "Raster")
