add_executable(grass-r-spread
    collect_ori.cpp
    deleteHa.cpp
    fixHa.cpp
    get_minHa.cpp
    insert2Ha.cpp
    insertHa.cpp
    main.cpp
    pick_dist.cpp
    pick_ignite.cpp
    ram2out.cpp
    replaceHa.cpp
    select_linksB.cpp
    spot.cpp
    spread.cpp
)
target_link_libraries(grass-r-spread PRIVATE grass-gis grass-linkm)
if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
    set(command_directory cmd)
    if(CMAKE_CONFIGURATION_TYPES)
        string(APPEND command_directory "/$<CONFIG>")
    endif()
    target_sources(grass-r-spread PRIVATE display.cpp)
    target_compile_definitions(grass-r-spread PRIVATE
        GRASS_SPREAD_DISPLAY
        GRASS_COMMAND_DIRECTORY="${command_directory}")
    target_process_features(grass-r-spread)
    target_link_libraries(grass-r-spread PRIVATE grass-display grass-raster)
    add_dependencies(grass-r-spread grass-d-rast)
endif()
set_target_properties(grass-r-spread PROPERTIES
    OUTPUT_NAME r.spread
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-spread "Raster")
