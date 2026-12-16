if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
    add_executable(grass-r-digit
        bnw_line.cpp
        create_map.cpp
        digitize.cpp
        get_area.cpp
        get_circle.cpp
        get_en.cpp
        get_label.cpp
        get_line.cpp
        get_map.cpp
        get_point.cpp
        get_type.cpp
        instruct.cpp
        main.cpp
        setup_graph.cpp
    )
    set(command_directory cmd)
    if(CMAKE_CONFIGURATION_TYPES)
        string(APPEND command_directory "/$<CONFIG>")
    endif()
    target_compile_definitions(grass-r-digit PRIVATE
        GRASS_COMMAND_DIRECTORY="${command_directory}")
    target_process_features(grass-r-digit)
    target_link_libraries(grass-r-digit PRIVATE
        grass-display grass-raster grass-gis grass-vask)
    add_dependencies(grass-r-digit grass-r-in-poly)
    set_target_properties(grass-r-digit PROPERTIES
        OUTPUT_NAME r.digit
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
    target_folder(grass-r-digit "Raster/Interactive")
endif()
