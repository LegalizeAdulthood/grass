include(CheckCXXSymbolExists)
check_cxx_symbol_exists(mkdtemp "stdlib.h" HAVE_MKDTEMP)
check_cxx_symbol_exists(setenv "stdlib.h" HAVE_SETENV)
if(HAVE_FORK_AND_SETPGID AND HAVE_WAITPID AND HAVE_SIGACTION AND
   HAVE_MKDTEMP AND HAVE_SETENV)
    add_executable(grass-session session.cpp unix_session.cpp)
    target_folder(grass-session "General")
    grass_install_runtime(etc session-launcher grass-session)

    string(REGEX MATCH "^[0-9]+" major_version "${VERSION_NUMBER}")
    set(launcher_name "grass${major_version}")
    configure_file(launcher.sh.in "${launcher_name}" @ONLY NEWLINE_STYLE UNIX)
    install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/${launcher_name}"
        DESTINATION bin COMPONENT session-launcher)
endif()
