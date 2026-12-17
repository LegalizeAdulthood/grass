add_executable(grass-d-rast main.cpp colors.cpp display.cpp mask.cpp)
target_link_libraries(grass-d-rast PRIVATE grass-d grass-display grass-raster grass-gis)
set_target_properties(grass-d-rast PROPERTIES
    OUTPUT_NAME d.rast
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-rast "Display")

if(TARGET grass-d-rast AND (USE_G_SOCKS OR USE_MONITOR_NAMED_PIPES))
    install(TARGETS grass-d-rast RUNTIME DESTINATION cmd COMPONENT gks-monitor)
endif()
