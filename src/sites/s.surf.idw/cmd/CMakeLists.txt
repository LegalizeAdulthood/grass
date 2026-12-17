add_executable(grass-s-surf-idw main.cpp read_sites.cpp)
target_link_libraries(grass-s-surf-idw PRIVATE grass-gis)
set_target_properties(grass-s-surf-idw PROPERTIES
    OUTPUT_NAME s.surf.idw
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-surf-idw "Sites")
