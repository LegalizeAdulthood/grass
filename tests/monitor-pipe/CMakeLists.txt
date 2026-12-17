add_executable(test-monitor-pipe pipe.cpp)
target_include_directories(test-monitor-pipe
    PRIVATE "${PROJECT_SOURCE_DIR}/src/libes/raster")
target_link_libraries(test-monitor-pipe PRIVATE grass-raster grass-gis)
target_folder(test-monitor-pipe "Tests")
add_test(NAME monitor-named-pipe-reconnect COMMAND test-monitor-pipe)
set_tests_properties(monitor-named-pipe-reconnect PROPERTIES TIMEOUT 25)

add_executable(test-monitor-pipe-backend backend.cpp)
target_link_libraries(test-monitor-pipe-backend PRIVATE grass-monitor-driver)
target_folder(test-monitor-pipe-backend "Tests")
add_test(NAME monitor-named-pipe-lifecycle
    COMMAND "${CMAKE_COMMAND}"
        "-Dscratch=${CMAKE_CURRENT_BINARY_DIR}/monitor fixture"
        "-Dbackend=$<TARGET_FILE:test-monitor-pipe-backend>"
        "-Dcontroller=$<TARGET_FILE:grass-d-mon>"
        "-Dstart=$<TARGET_FILE:grass-mon-start>"
        "-Dstop=$<TARGET_FILE:grass-mon-stop>"
        "-Dstatus=$<TARGET_FILE:grass-mon-status>"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/lifecycle.cmake")
set_tests_properties(monitor-named-pipe-lifecycle PROPERTIES TIMEOUT 35)
