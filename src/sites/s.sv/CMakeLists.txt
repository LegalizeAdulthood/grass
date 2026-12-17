add_executable(grass-s-sv main.cpp)
target_link_libraries(grass-s-sv PRIVATE grass-site-plot grass-gis)
set_target_properties(grass-s-sv PROPERTIES
    OUTPUT_NAME s.sv
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-s-sv "Sites")
