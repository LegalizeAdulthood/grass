add_executable(grass-v-report main.cpp format.cpp header.cpp label.cpp parse.cpp prt_report.cpp do_v_stats.cpp prt_unit.cpp report.cpp stats.cpp sums.cpp)
target_link_libraries(grass-v-report PRIVATE grass-vect32 grass-gis)
target_include_directories(grass-v-report PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
set_target_properties(grass-v-report PROPERTIES
    OUTPUT_NAME v.report
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-report "Contributed")

grass_install_commands(contributed-utilities grass-v-report)
