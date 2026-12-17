add_executable(grass-s-out-e00 s.out.e00.cpp)
target_link_libraries(grass-s-out-e00 PRIVATE grass-gis)
set_target_properties(grass-s-out-e00 PROPERTIES
    OUTPUT_NAME s.out.e00
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-out-e00 "Sites")
