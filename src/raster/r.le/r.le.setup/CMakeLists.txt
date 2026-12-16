add_subdirectory(polytocell)
if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
    add_executable(grass-r-le-setup
        ask_group.cpp
        main.cpp
        mv_wind.cpp
        sample.cpp
        setup.cpp
        user_input.cpp
    )
    set(command_directory cmd)
    if(CMAKE_CONFIGURATION_TYPES)
        string(APPEND command_directory "/$<CONFIG>")
    endif()
    target_compile_definitions(grass-r-le-setup PRIVATE
        GRASS_COMMAND_DIRECTORY="${command_directory}")
    target_process_features(grass-r-le-setup)
    target_include_directories(grass-r-le-setup PRIVATE "${PROJECT_BINARY_DIR}/include")
    target_link_libraries(grass-r-le-setup PRIVATE
        grass-display grass-raster grass-gis grass-d grass-vask grass-linkm)
    add_dependencies(grass-r-le-setup grass-d-frame grass-d-erase grass-d-rast grass-le-poly-to-bmif grass-le-bmif-to-cell)
    set_target_properties(grass-r-le-setup PROPERTIES
        OUTPUT_NAME r.le.setup
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
    target_folder(grass-r-le-setup "Raster/Interactive")
endif()
