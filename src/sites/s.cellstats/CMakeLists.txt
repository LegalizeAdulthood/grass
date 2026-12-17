add_library(grass-site-cell-statistics STATIC cell_site.cpp univar.cpp)
target_link_libraries(grass-site-cell-statistics PRIVATE grass-gis)
target_folder(grass-site-cell-statistics "Sites")

add_executable(grass-s-cellstats main.cpp)
target_link_libraries(grass-s-cellstats PRIVATE grass-site-cell-statistics grass-site-file grass-gis)
set_target_properties(grass-s-cellstats PROPERTIES
    OUTPUT_NAME s.cellstats
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-cellstats "Sites")
