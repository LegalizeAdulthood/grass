include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-v-report-inter
    ask_layers.cpp ask_units.cpp main.cpp run_report.cpp)
set(report_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND report_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-v-report-inter PRIVATE
    GRASS_COMMAND_DIRECTORY="${report_directory}")
target_process_features(grass-v-report-inter)
target_link_libraries(grass-v-report-inter PRIVATE grass-gis grass-vask)
add_dependencies(grass-v-report-inter grass-v-report)
set_target_properties(grass-v-report-inter PROPERTIES
    OUTPUT_NAME v.report
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-v-report-inter "Vector/Contributed")

grass_install_interactive(contributed-utilities grass-v-report-inter)
grass_install_frontends(contributed-utilities v.report)
