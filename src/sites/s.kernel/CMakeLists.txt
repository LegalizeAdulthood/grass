add_executable(grass-s-kernel main.cpp)
target_link_libraries(grass-s-kernel PRIVATE grass-gis)
set_target_properties(grass-s-kernel PROPERTIES
    OUTPUT_NAME s.kernel
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-kernel "Sites")
