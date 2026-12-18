function(grass_install_shell_script source destination)
    # g.parser checks this literal marker before resuming a script.
    set(ARGS_PARSED "@ARGS_PARSED@")
    get_filename_component(name "${source}" NAME)
    set(output "${CMAKE_CURRENT_BINARY_DIR}/${destination}/${name}")
    configure_file("${source}" "${output}" @ONLY NEWLINE_STYLE UNIX)
    install(PROGRAMS "${output}" DESTINATION "${destination}" COMPONENT command-scripts)
endfunction()

foreach(script IN ITEMS g.manual g.mlist g.mremove g.projinfo)
    grass_install_shell_script("${script}/${script}" scripts)
endforeach()
