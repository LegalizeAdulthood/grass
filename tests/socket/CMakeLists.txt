add_executable(test-gis-local-socket local_socket.cpp)
target_link_libraries(test-gis-local-socket PRIVATE grass-gis)
target_folder(test-gis-local-socket "Tests")
add_test(NAME gis-local-socket COMMAND test-gis-local-socket)
