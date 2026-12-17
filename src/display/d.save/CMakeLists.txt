if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO OR USE_MONITOR_NAMED_PIPES)
    add_executable(grass-d-save main.cpp)
    target_link_libraries(grass-d-save PRIVATE grass-display grass-raster grass-gis)
    set_target_properties(grass-d-save PROPERTIES
        OUTPUT_NAME d.save
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder(grass-d-save "Display")
    install(TARGETS grass-d-save RUNTIME DESTINATION cmd COMPONENT gks-monitor)
endif()
