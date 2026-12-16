add_executable(grass-r-profile main.cpp read_rast.cpp)
target_link_libraries(grass-r-profile PRIVATE grass-gis)
if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    target_compile_definitions(grass-r-profile PRIVATE GRASS_PROFILE_MONITOR)
    target_link_libraries(grass-r-profile PRIVATE grass-d grass-display grass-raster)
endif()
set_target_properties(grass-r-profile PROPERTIES
    OUTPUT_NAME r.profile
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-profile "Raster")
