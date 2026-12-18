include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
add_executable(grass-ps-map-inter
    main.cpp PSmap.cpp ask_bg.cpp ask_cell.cpp ask_color.cpp ask_grid.cpp
    ask_header.cpp ask_icon.cpp ask_labels.cpp ask_legend.cpp ask_masked.cpp
    ask_scale.cpp ask_sites.cpp ask_vect.cpp ask_width.cpp hitreturn.cpp
    input.cpp newscreen.cpp record.cpp scan_color.cpp scan_scale.cpp yes.cpp)
target_link_libraries(grass-ps-map-inter PRIVATE grass-gis)
target_process_features(grass-ps-map-inter)
target_compile_definitions(grass-ps-map-inter PRIVATE
    GRASS_COMMAND_DIRECTORY="cmd$<$<BOOL:${CMAKE_CONFIGURATION_TYPES}>:/$<CONFIG>>")
add_dependencies(grass-ps-map-inter grass-ps-map)
set_target_properties(grass-ps-map-inter PROPERTIES
    OUTPUT_NAME ps.map
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-ps-map-inter "Print")

grass_install_interactive(print-tools grass-ps-map-inter)
grass_install_frontends(print-tools ps.map)
