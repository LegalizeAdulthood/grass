add_executable(grass-s-qcount main.cpp count.cpp findquads.cpp indices.cpp)
target_link_libraries(grass-s-qcount PRIVATE grass-gis)
set_target_properties(grass-s-qcount PROPERTIES
    OUTPUT_NAME s.qcount
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-qcount "Sites")
