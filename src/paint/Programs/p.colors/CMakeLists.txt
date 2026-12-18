if(TARGET grass-paint-applib AND TARGET grass-vask)
    add_executable(grass-p-colors main.cpp)
    target_link_libraries(grass-p-colors PRIVATE grass-paint-applib grass-vask grass-gis)
    set_target_properties(grass-p-colors PROPERTIES
        OUTPUT_NAME p.colors
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
    target_folder(grass-p-colors "Paint")
    grass_install_interactive(print-tools grass-p-colors)
    grass_install_frontends(print-tools p.colors)
endif()
