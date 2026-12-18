if(TARGET grass-paint-applib)
    add_executable(grass-p-chart main.cpp)
    target_link_libraries(grass-p-chart PRIVATE grass-paint-applib grass-gis)
    set_target_properties(grass-p-chart PROPERTIES
        OUTPUT_NAME p.chart
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder(grass-p-chart "Paint")
    grass_install_commands(print-tools grass-p-chart)
endif()
