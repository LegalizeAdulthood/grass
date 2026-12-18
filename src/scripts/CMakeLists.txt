if(HAVE_UNISTD_H)
    add_subdirectory(contrib)
    foreach(script IN ITEMS d.monsize d.redraw d.resize)
        configure_file("contrib/${script}/${script}" "${script}"
            @ONLY NEWLINE_STYLE UNIX)
        install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/${script}"
            DESTINATION scripts COMPONENT display-scripts)
    endforeach()
    set(ARGS_PARSED "@ARGS_PARSED@")
    foreach(script IN ITEMS d.rast.leg/d.rast.leg d.rast.leg/d.rast.leg2
                            d.sites.icons/d.sites.icons d.3d.views/d.3d.views)
        get_filename_component(name "${script}" NAME)
        configure_file("contrib/${script}" "${name}" @ONLY NEWLINE_STYLE UNIX)
        install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/${name}"
            DESTINATION scripts COMPONENT display-scripts)
    endforeach()
    if(GRASS_BASH)
        configure_file(contrib/d.rast.labels/d.rast.labels d.rast.labels
            @ONLY NEWLINE_STYLE UNIX)
        install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/d.rast.labels"
            DESTINATION scripts COMPONENT display-scripts)
    endif()
    if(GRASS_CSH)
        configure_file(contrib/d.rast.rescale/d.rast.rescale d.rast.rescale
            @ONLY NEWLINE_STYLE UNIX)
        install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/d.rast.rescale"
            DESTINATION scripts COMPONENT display-scripts)
    endif()
    if(TARGET grass-monitor-cell AND TARGET grass-r-out-tiff)
        configure_file(contrib/d.out.tiff/d.out.tiff d.out.tiff @ONLY NEWLINE_STYLE UNIX)
        install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/d.out.tiff"
            DESTINATION scripts COMPONENT display-scripts)
    endif()
    if(TARGET grass-monitor-png)
        configure_file(contrib/d.out.png/d.out.png d.out.png @ONLY NEWLINE_STYLE UNIX)
        install(PROGRAMS "${CMAKE_CURRENT_BINARY_DIR}/d.out.png"
            DESTINATION scripts COMPONENT legacy-png-monitor)
    endif()
endif()
