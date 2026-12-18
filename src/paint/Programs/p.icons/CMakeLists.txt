include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-p-icons main.cpp)
target_link_libraries(grass-p-icons PRIVATE grass-icon grass-gis)
target_process_features(grass-p-icons)
set_target_properties(grass-p-icons PROPERTIES
    OUTPUT_NAME p.icons
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-p-icons "Paint")

grass_install_interactive(print-tools grass-p-icons)
grass_install_frontends(print-tools p.icons)
