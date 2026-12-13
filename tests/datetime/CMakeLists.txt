add_executable(test-datetime datetime.cpp)
target_link_libraries(test-datetime PRIVATE grass-datetime GTest::gtest_main)
target_folder(test-datetime "Tests")

gtest_discover_tests(test-datetime)
