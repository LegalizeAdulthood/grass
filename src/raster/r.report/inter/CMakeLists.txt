add_executable(grass-r-report-inter
    ask_layers.cpp ask_units.cpp main.cpp run_report.cpp)
target_include_directories(grass-r-report-inter PRIVATE
    "${PROJECT_SOURCE_DIR}/src/general/private")
set(report_directory cmd)
if(CMAKE_CONFIGURATION_TYPES)
    string(APPEND report_directory "/$<CONFIG>")
endif()
target_compile_definitions(grass-r-report-inter PRIVATE
    GRASS_REPORT_DIRECTORY="${report_directory}"
    GRASS_EXECUTABLE_SUFFIX="${CMAKE_EXECUTABLE_SUFFIX}"
    $<$<BOOL:${HAVE_EXECVP}>:HAVE_EXECVP>
    $<$<BOOL:${HAVE_SPAWNVP}>:HAVE_SPAWNVP>)
target_link_libraries(grass-r-report-inter PRIVATE grass-gis grass-vask)
add_dependencies(grass-r-report-inter grass-r-report)
set_target_properties(grass-r-report-inter PROPERTIES
    OUTPUT_NAME r.report
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-r-report-inter "Raster/Interactive")
