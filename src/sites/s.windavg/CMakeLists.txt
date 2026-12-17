add_executable(grass-s-windavg main.cpp)
target_link_libraries(grass-s-windavg PRIVATE grass-site-file grass-gis)
set_target_properties(grass-s-windavg PROPERTIES
    OUTPUT_NAME s.windavg
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-windavg "Sites")
