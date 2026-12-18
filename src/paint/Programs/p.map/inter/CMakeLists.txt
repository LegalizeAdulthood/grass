if(TARGET grass-p-map)
    include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")
    add_executable(grass-p-map-inter
        main.cpp Pmap.cpp ask_bg.cpp ask_cell.cpp ask_color.cpp ask_legend.cpp
        ask_grid.cpp ask_icon.cpp ask_labels.cpp ask_masked.cpp ask_scale.cpp
        ask_sites.cpp ask_vect.cpp ask_width.cpp hitreturn.cpp input.cpp newscreen.cpp
        record.cpp scan_color.cpp scan_scale.cpp yes.cpp)
    target_link_libraries(grass-p-map-inter PRIVATE grass-icon grass-paint-applib grass-gis)
    target_process_features(grass-p-map-inter)
    target_compile_definitions(grass-p-map-inter PRIVATE
        GRASS_COMMAND_DIRECTORY="cmd$<$<BOOL:${CMAKE_CONFIGURATION_TYPES}>:/$<CONFIG>>")
    add_dependencies(grass-p-map-inter grass-p-map)
    set_target_properties(grass-p-map-inter PROPERTIES
        OUTPUT_NAME p.map
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
    target_folder(grass-p-map-inter "Paint")
    grass_install_interactive(print-tools grass-p-map-inter)
    grass_install_frontends(print-tools p.map)
endif()
