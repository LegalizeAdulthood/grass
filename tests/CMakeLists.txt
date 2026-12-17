include(GoogleTest)

find_package(GTest CONFIG REQUIRED)

add_subdirectory(datetime)
add_subdirectory(gks)
add_subdirectory(location)
add_subdirectory(process)
if(HAVE_UNIX_DOMAIN_SOCKETS)
    add_subdirectory(socket)
endif()
