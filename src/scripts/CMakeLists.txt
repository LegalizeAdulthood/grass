if(HAVE_UNISTD_H)
    add_subdirectory(contrib)
    foreach(script IN ITEMS d.monsize d.redraw d.resize)
        configure_file("contrib/${script}/${script}" "${script}"
            @ONLY NEWLINE_STYLE UNIX)
        install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/${script}"
            DESTINATION scripts COMPONENT display-scripts)
    endforeach()
    if(TARGET grass-monitor-png)
        configure_file(contrib/d.out.png/d.out.png d.out.png @ONLY NEWLINE_STYLE UNIX)
        install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/d.out.png"
            DESTINATION scripts COMPONENT legacy-png-monitor)
    endif()
endif()
