add_executable(grass-d-mon main.cpp ../process.cpp)
target_include_directories(grass-d-mon PRIVATE ..
    "${PROJECT_BINARY_DIR}/include" "${PROJECT_SOURCE_DIR}/src/general/private")
target_link_libraries(grass-d-mon PRIVATE grass-gis)
set_target_properties(grass-d-mon PROPERTIES OUTPUT_NAME d.mon
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-mon "Display/Monitor")

if(USE_G_SOCKS OR USE_MONITOR_NAMED_PIPES)
    install(TARGETS grass-d-mon RUNTIME DESTINATION cmd COMPONENT gks-monitor)
endif()
