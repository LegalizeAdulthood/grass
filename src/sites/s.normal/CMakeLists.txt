add_executable(grass-s-normal main.cpp scancats.cpp)
target_link_libraries(grass-s-normal PRIVATE grass-sites-cdhc grass-gis)
set_target_properties(grass-s-normal PROPERTIES
    OUTPUT_NAME s.normal
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-normal "Sites")
