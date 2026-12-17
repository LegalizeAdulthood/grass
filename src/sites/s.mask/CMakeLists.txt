add_executable(grass-s-mask s.mask.cpp)
target_link_libraries(grass-s-mask PRIVATE grass-site-file grass-gis)
set_target_properties(grass-s-mask PROPERTIES
    OUTPUT_NAME s.mask
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-mask "Sites")
