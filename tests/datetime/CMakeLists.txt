add_executable(test-datetime datetime.c)
target_link_libraries(test-datetime PRIVATE grass_datetime)
target_folder(test-datetime "Tests")

add_test(NAME datetime.leap-year-february COMMAND test-datetime)
