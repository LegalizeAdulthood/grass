add_executable(grass-m-proj2 main.cpp get_deg.cpp get_stp.cpp geo_func.cpp process.cpp input.cpp output.cpp)
target_link_libraries(grass-m-proj2 PRIVATE grass-proj grass-gis)
set_target_properties(grass-m-proj2 PROPERTIES
    OUTPUT_NAME m.proj2
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-proj2 "Miscellaneous")
target_include_directories(grass-m-proj2 PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")

grass_install_commands(misc-projection grass-m-proj2)
