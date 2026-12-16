if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
    add_executable(grass-r-le-trace
        main.cpp
        user_input.cpp
    )
    set(command_directory cmd)
    if(CMAKE_CONFIGURATION_TYPES)
        string(APPEND command_directory "/$<CONFIG>")
    endif()
    target_compile_definitions(grass-r-le-trace PRIVATE
        GRASS_COMMAND_DIRECTORY="${command_directory}")
    target_process_features(grass-r-le-trace)
    target_include_directories(grass-r-le-trace PRIVATE "${PROJECT_BINARY_DIR}/include")
    target_link_libraries(grass-r-le-trace PRIVATE
        grass-display grass-raster grass-gis grass-d grass-vask grass-linkm)
    add_dependencies(grass-r-le-trace grass-d-frame grass-d-erase grass-d-rast)
    set_target_properties(grass-r-le-trace PROPERTIES
        OUTPUT_NAME r.le.trace
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
    target_folder(grass-r-le-trace "Raster/Interactive")
endif()
