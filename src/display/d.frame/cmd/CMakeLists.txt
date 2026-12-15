add_executable(grass-d-frame frame.cpp)
target_link_libraries(grass-d-frame PRIVATE grass-d grass-display grass-raster grass-gis)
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
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc")
    target_folder("grass-frame-${helper}" "Display/Frames")
endforeach()
