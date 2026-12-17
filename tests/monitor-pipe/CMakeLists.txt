add_executable(test-monitor-pipe pipe.cpp)
target_include_directories(test-monitor-pipe
    PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/raster")
target_link_libraries(test-monitor-pipe PRIVATE grass-raster grass-gis)
target_folder(test-monitor-pipe "Tests")
add_test(NAME monitor-named-pipe-reconnect COMMAND test-monitor-pipe)
set_tests_properties(monitor-named-pipe-reconnect PROPERTIES TIMEOUT 25)
