add_executable(grass-m-flip main.cpp flip.cpp)
target_link_libraries(grass-m-flip PRIVATE grass-gis)
set_target_properties(grass-m-flip PROPERTIES
    OUTPUT_NAME m.flip
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-flip "Miscellaneous")
