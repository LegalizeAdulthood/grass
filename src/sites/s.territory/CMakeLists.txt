add_library(grass-site-territory STATIC load.cpp territory.cpp)
target_link_libraries(grass-site-territory PRIVATE grass-gis)
target_folder(grass-site-territory "Sites")

add_executable(grass-s-territory main.cpp)
target_link_libraries(grass-s-territory PRIVATE grass-site-territory grass-site-file grass-gis)
set_target_properties(grass-s-territory PROPERTIES
    OUTPUT_NAME s.territory
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-territory "Sites")
