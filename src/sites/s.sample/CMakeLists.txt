add_library(grass-site-sample-methods STATIC nearest.cpp bilinear.cpp cubic.cpp utils.cpp)
target_link_libraries(grass-site-sample-methods PRIVATE grass-gis)
target_folder(grass-site-sample-methods "Sites")

add_executable(grass-s-sample main.cpp)
target_link_libraries(grass-s-sample PRIVATE grass-site-sample-methods grass-site-file grass-gis)
set_target_properties(grass-s-sample PROPERTIES
    OUTPUT_NAME s.sample
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-sample "Sites")
