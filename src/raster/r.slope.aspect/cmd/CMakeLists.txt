add_executable(grass-r-slope-aspect main.cpp opennew.cpp)
target_link_libraries(grass-r-slope-aspect PRIVATE grass-gis)
set_target_properties(grass-r-slope-aspect PROPERTIES
    OUTPUT_NAME r.slope.aspect
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-slope-aspect "Raster")
