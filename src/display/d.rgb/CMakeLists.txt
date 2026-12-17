if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO OR USE_MONITOR_NAMED_PIPES)
    add_executable(grass-d-rgb main.cpp)
    target_link_libraries(grass-d-rgb PRIVATE grass-display grass-raster grass-gis)
    set_target_properties(grass-d-rgb PROPERTIES
        OUTPUT_NAME d.rgb
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder(grass-d-rgb "Display")
endif()

if(TARGET grass-d-rgb AND (USE_G_SOCKS OR USE_MONITOR_NAMED_PIPES))
    install(TARGETS grass-d-rgb RUNTIME DESTINATION cmd COMPONENT gks-monitor)
endif()
