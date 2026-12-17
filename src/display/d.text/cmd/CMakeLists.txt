add_executable(grass-d-text main.cpp)
target_include_directories(grass-d-text PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-d-text PRIVATE grass-display grass-raster grass-gis)
set_target_properties(grass-d-text PROPERTIES
    OUTPUT_NAME d.text
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-text "Display")

if(TARGET grass-d-text AND (USE_G_SOCKS OR USE_MONITOR_NAMED_PIPES))
    install(TARGETS grass-d-text RUNTIME DESTINATION cmd COMPONENT gks-monitor)
endif()
