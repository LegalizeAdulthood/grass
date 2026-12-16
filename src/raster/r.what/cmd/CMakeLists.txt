add_executable(grass-r-what main.cpp die.cpp usage.cpp)
target_include_directories(grass-r-what PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-what PRIVATE grass-gis)
set_target_properties(grass-r-what PROPERTIES
    OUTPUT_NAME r.what
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-what "Raster")
