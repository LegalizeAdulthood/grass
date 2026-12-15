add_executable(grass-g-remove init.cpp remove.cpp)
target_link_libraries(grass-g-remove PRIVATE grass-manage grass-gis)
set_target_properties(grass-g-remove PROPERTIES
    OUTPUT_NAME g.remove
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-remove "General")
