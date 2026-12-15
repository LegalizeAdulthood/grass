add_executable(grass-mon-list list.cpp)
target_link_libraries(grass-mon-list PRIVATE grass-raster grass-gis)
set_target_properties(grass-mon-list PROPERTIES OUTPUT_NAME mon.list)
target_folder(grass-mon-list "Display/Monitor")

add_executable(grass-mon-which which.cpp)
target_link_libraries(grass-mon-which PRIVATE grass-gis)
set_target_properties(grass-mon-which PROPERTIES OUTPUT_NAME mon.which)
target_folder(grass-mon-which "Display/Monitor")

if(USE_G_SOCKS OR GRASS_USE_MONITOR_FIFO)
    foreach(helper IN ITEMS release select start status stop)
        add_executable("grass-mon-${helper}" "${helper}.cpp")
        target_link_libraries("grass-mon-${helper}" PRIVATE
            grass-display grass-raster grass-gis)
        target_include_directories("grass-mon-${helper}" PRIVATE
            "${PROJECT_BINARY_DIR}/include")
        set_target_properties("grass-mon-${helper}" PROPERTIES
            OUTPUT_NAME "mon.${helper}")
        target_folder("grass-mon-${helper}" "Display/Monitor")
    endforeach()
endif()
