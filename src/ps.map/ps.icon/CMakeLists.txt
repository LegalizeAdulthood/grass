if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    add_executable(grass-ps-icon
        main.cpp icon_file.cpp draw_grid.cpp make_icon.cpp save_icon.cpp show_icon.cpp)
    target_link_libraries(grass-ps-icon PRIVATE grass-display grass-raster grass-gis)
    set_target_properties(grass-ps-icon PROPERTIES
        OUTPUT_NAME ps.icon
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder(grass-ps-icon "Print")
    grass_install_commands(print-tools grass-ps-icon)
endif()
