add_executable(grass-mon-list list.cpp)
target_link_libraries(grass-mon-list PRIVATE grass-raster grass-gis)
set_target_properties(grass-mon-list PROPERTIES OUTPUT_NAME mon.list)
target_folder(grass-mon-list "Display/Monitor")

add_executable(grass-mon-which which.cpp)
target_link_libraries(grass-mon-which PRIVATE grass-gis)
set_target_properties(grass-mon-which PROPERTIES OUTPUT_NAME mon.which)
target_folder(grass-mon-which "Display/Monitor")

if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO OR USE_MONITOR_NAMED_PIPES)
    foreach(helper IN ITEMS release select start status stop)
        add_executable("grass-mon-${helper}" "${helper}.cpp")
        target_link_libraries("grass-mon-${helper}" PRIVATE
            grass-display grass-raster grass-gis)
        target_include_directories("grass-mon-${helper}" PRIVATE
            "${PROJECT_BINARY_DIR}/include"
            "${PROJECT_SOURCE_DIR}/src/libes/raster"
            "${PROJECT_SOURCE_DIR}/src/general/private")
        set_target_properties("grass-mon-${helper}" PROPERTIES
            OUTPUT_NAME "mon.${helper}")
        target_folder("grass-mon-${helper}" "Display/Monitor")
    endforeach()
endif()
get_property(monitor_helper_targets DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
foreach(target IN LISTS monitor_helper_targets)
    set_target_properties("${target}" PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
endforeach()

if(USE_G_SOCKS OR USE_MONITOR_NAMED_PIPES)
    install(TARGETS ${monitor_helper_targets} RUNTIME DESTINATION etc COMPONENT gks-monitor)
endif()
