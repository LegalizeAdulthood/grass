add_executable(grass-r-info-inter main.cpp more_print.cpp)
target_link_libraries(grass-r-info-inter PRIVATE grass-r-info-report)
set_target_properties(grass-r-info-inter PROPERTIES
    OUTPUT_NAME r.info
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-info-inter "Raster/Interactive")
