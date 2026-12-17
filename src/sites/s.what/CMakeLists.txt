add_executable(grass-s-what main.cpp loadsites.cpp what.cpp)
target_link_libraries(grass-s-what PRIVATE grass-gis grass-datetime)
set_target_properties(grass-s-what PROPERTIES
    OUTPUT_NAME s.what
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-what "Sites")
target_include_directories(grass-s-what PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
