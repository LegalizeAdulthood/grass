add_executable(grass-p-select-inter main.cpp)
target_link_libraries(grass-p-select-inter PRIVATE grass-painter-selection)
set_target_properties(grass-p-select-inter PROPERTIES
    OUTPUT_NAME p.select
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-p-select-inter "Paint")

grass_install_interactive(print-tools grass-p-select-inter)
grass_install_frontends(print-tools p.select)
