if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO OR USE_MONITOR_NAMED_PIPES)
    add_executable(grass-d-info main.cpp)
    target_link_libraries(grass-d-info PRIVATE grass-display grass-raster grass-gis)
    set_target_properties(grass-d-info PROPERTIES
        OUTPUT_NAME d.info
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder(grass-d-info "Display")
    install(TARGETS grass-d-info RUNTIME DESTINATION cmd COMPONENT gks-monitor)
endif()
