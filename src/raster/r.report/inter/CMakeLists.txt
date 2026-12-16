include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-report-inter
    ask_layers.cpp ask_units.cpp main.cpp run_report.cpp)
set(report_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND report_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-report-inter PRIVATE
    GRASS_REPORT_DIRECTORY="${report_directory}")
target_process_features(grass-r-report-inter)
target_link_libraries(grass-r-report-inter PRIVATE grass-gis grass-vask)
add_dependencies(grass-r-report-inter grass-r-report)
set_target_properties(grass-r-report-inter PROPERTIES
    OUTPUT_NAME r.report
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-report-inter "Raster/Interactive")
