add_executable(grass-m-rot90 main.cpp)
target_link_libraries(grass-m-rot90 PRIVATE grass-rotate-elevation grass-gis)
target_include_directories(grass-m-rot90 PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-m-rot90 PROPERTIES
    OUTPUT_NAME m.rot90
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-rot90 "Miscellaneous")
