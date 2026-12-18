function(grass_install_runtime destination component)
    install(TARGETS ${ARGN} RUNTIME DESTINATION "${destination}" COMPONENT "${component}")
    if(COMMAND x_vcpkg_install_local_dependencies AND NOT X_VCPKG_APPLOCAL_DEPS_INSTALL)
        x_vcpkg_install_local_dependencies(
            TARGETS ${ARGN}
            DESTINATION "${destination}"
            COMPONENT "${component}")
    endif()
endfunction()

function(grass_install_commands component)
    grass_install_runtime(etc/bin/cmd "${component}" ${ARGN})
endfunction()

function(grass_install_interactive component)
    grass_install_runtime(etc/bin/inter "${component}" ${ARGN})
endfunction()

function(grass_install_frontends component)
    foreach(command IN LISTS ARGN)
        install(PROGRAMS "$<TARGET_FILE:grass-front-end>" DESTINATION bin
            RENAME "${command}${CMAKE_EXECUTABLE_SUFFIX}" COMPONENT "${component}")
    endforeach()
endfunction()

function(grass_install_command_provider provider component)
    get_target_property(provider_type "${provider}" TYPE)
    if(provider_type STREQUAL "SHARED_LIBRARY")
        install(IMPORTED_RUNTIME_ARTIFACTS "${provider}"
            LIBRARY DESTINATION lib COMPONENT "${component}"
            RUNTIME DESTINATION etc/bin/cmd COMPONENT "${component}")
    endif()
    if(provider_type STREQUAL "SHARED_LIBRARY" AND CMAKE_SHARED_LIBRARY_RUNTIME_CXX_FLAG)
        if(CMAKE_PLATFORM_HAS_INSTALLNAME)
            set(loader_path "@loader_path")
        else()
            set(loader_path "$ORIGIN")
        endif()
        set_property(TARGET ${ARGN} APPEND PROPERTY
            INSTALL_RPATH "${loader_path}/../../../lib")
    endif()
endfunction()
