add_executable(grass-p-select main.cpp)
target_link_libraries(grass-p-select PRIVATE grass-painter-selection)
set_target_properties(grass-p-select PROPERTIES
    OUTPUT_NAME p.select
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-p-select "Paint")

grass_install_commands(print-tools grass-p-select)
