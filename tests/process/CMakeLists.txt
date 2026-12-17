add_executable(test-process-helper helper.cpp)
set_target_properties(test-process-helper PROPERTIES OUTPUT_NAME "GIS child helper")
target_folder(test-process-helper "Tests")

add_executable(test-process process.cpp)
target_include_directories(test-process PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(test-process PRIVATE grass-gis)
target_folder(test-process "Tests")
add_test(NAME gis-process-exit
    COMMAND test-process "$<TARGET_FILE:test-process-helper>")
add_test(NAME gis-process-signal-restore
    COMMAND test-process "$<TARGET_FILE:test-process-helper>" signal)
