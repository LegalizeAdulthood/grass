if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO OR USE_MONITOR_NAMED_PIPES)
    add_executable(grass-d-erase main.cpp)
    target_link_libraries(grass-d-erase PRIVATE grass-d grass-display grass-raster grass-gis)
    set_target_properties(grass-d-erase PROPERTIES
        OUTPUT_NAME d.erase
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder(grass-d-erase "Display")
    grass_install_commands(gks-monitor grass-d-erase)
endif()
