add_executable(grass-d-frame frame.cpp)
target_link_libraries(grass-d-frame PRIVATE grass-d grass-display grass-raster grass-gis grass-monitor-process)
set_target_properties(grass-d-frame PROPERTIES
    OUTPUT_NAME d.frame
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-d-frame "Display")

foreach(helper IN ITEMS create select dumper list)
    add_executable("grass-frame-${helper}" "${helper}.cpp")
    target_link_libraries("grass-frame-${helper}" PRIVATE
        grass-d grass-display grass-raster grass-gis)
    set_target_properties("grass-frame-${helper}" PROPERTIES
        OUTPUT_NAME "frame.${helper}"
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc$<0:>")
    target_folder("grass-frame-${helper}" "Display/Frames")
endforeach()
install(TARGETS grass-d-frame RUNTIME DESTINATION cmd COMPONENT gks-monitor)
install(TARGETS grass-frame-create grass-frame-select grass-frame-dumper grass-frame-list
    RUNTIME DESTINATION etc COMPONENT gks-monitor)
