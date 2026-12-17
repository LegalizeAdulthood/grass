add_executable(grass-s-proj main.cpp)
target_link_libraries(grass-s-proj PRIVATE grass-vector-projection grass-site-file grass-gis)
set_target_properties(grass-s-proj PROPERTIES
    OUTPUT_NAME s.proj
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-proj "Sites")
target_include_directories(grass-s-proj PRIVATE "${PROJECT_SOURCE_DIR}/src/mapdev/v.proj")
