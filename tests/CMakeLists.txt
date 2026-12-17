include(GoogleTest)

find_package(GTest CONFIG REQUIRED)

add_subdirectory(datetime)
add_subdirectory(gks)
add_subdirectory(location)
add_subdirectory(process)
if(HAVE_POSIX_LOCAL_SOCKET_API)
    add_subdirectory(socket)
endif()
add_subdirectory(headless)
