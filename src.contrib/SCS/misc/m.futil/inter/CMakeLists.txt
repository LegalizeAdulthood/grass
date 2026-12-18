include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-m-futil main.cpp)
target_process_features(grass-m-futil)
target_link_libraries(grass-m-futil PRIVATE grass-gis)
add_dependencies(grass-m-futil grass-futil-merge grass-futil-rearng grass-futil-rewrite)
set_target_properties(grass-m-futil PROPERTIES
    OUTPUT_NAME m.futil
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-m-futil "Contributed")

grass_install_interactive(contributed-utilities grass-m-futil)
grass_install_frontends(contributed-utilities m.futil)
