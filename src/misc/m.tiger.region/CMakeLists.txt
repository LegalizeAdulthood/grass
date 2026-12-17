add_executable(grass-m-tiger-region main.cpp)
target_link_libraries(grass-m-tiger-region PRIVATE grass-coorcnv grass-gis)
set_target_properties(grass-m-tiger-region PROPERTIES
    OUTPUT_NAME m.tiger.region
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-tiger-region "Miscellaneous")
target_include_directories(grass-m-tiger-region PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
