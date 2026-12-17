add_executable(grass-s-probplt probplot.cpp zstats.cpp)
target_link_libraries(grass-s-probplt PRIVATE grass-site-plot grass-gis)
set_target_properties(grass-s-probplt PROPERTIES
    OUTPUT_NAME s.probplt
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-probplt "Sites")
