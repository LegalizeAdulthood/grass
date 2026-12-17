add_executable(grass-m-dma-usgs-read main.cpp)
target_link_libraries(grass-m-dma-usgs-read PRIVATE grass-gis)
set_target_properties(grass-m-dma-usgs-read PROPERTIES
    OUTPUT_NAME m.dmaUSGSread
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-dma-usgs-read "Miscellaneous")
