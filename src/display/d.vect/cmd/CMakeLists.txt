add_executable(grass-d-vect main.cpp plotCat.cpp plot1.cpp plot2.cpp use_plot1.cpp)
target_link_libraries(grass-d-vect PRIVATE grass-display grass-raster grass-vect32 grass-gis)
set_target_properties(grass-d-vect PROPERTIES
    OUTPUT_NAME d.vect
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-vect "Display")

if(USE_G_SOCKS OR USE_MONITOR_NAMED_PIPES)
    install(TARGETS grass-d-vect RUNTIME DESTINATION cmd COMPONENT gks-monitor)
endif()
