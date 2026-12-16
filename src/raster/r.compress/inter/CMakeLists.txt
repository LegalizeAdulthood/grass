add_executable(grass-r-compress-inter main.cpp)
target_link_libraries(grass-r-compress-inter PRIVATE grass-r-compress-common)
set_target_properties(grass-r-compress-inter PROPERTIES
    OUTPUT_NAME r.compress
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-compress-inter "Raster/Interactive")
