add_executable(grass-s-random main.cpp)
target_link_libraries(grass-s-random PRIVATE grass-site-file grass-gis)
set_target_properties(grass-s-random PROPERTIES
    OUTPUT_NAME s.random
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-random "Sites")
