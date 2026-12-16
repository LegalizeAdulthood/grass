include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-average main.cpp)
target_process_features(grass-r-average)
target_link_libraries(grass-r-average PRIVATE grass-gis)
add_dependencies(grass-r-average grass-r-stats grass-r-recode)
set_target_properties(grass-r-average PROPERTIES
    OUTPUT_NAME r.average
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-average "Raster")
