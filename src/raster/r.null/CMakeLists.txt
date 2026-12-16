add_executable(grass-r-null null.cpp mask.cpp)
target_include_directories(grass-r-null PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-null PRIVATE grass-gis)
set_target_properties(grass-r-null PROPERTIES
    OUTPUT_NAME r.null
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-null "Raster")
