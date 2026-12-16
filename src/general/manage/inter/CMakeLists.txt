function(add_grass_manage_menu command source)
    add_executable(grass-g-${command}-inter ${source})
    target_link_libraries(grass-g-${command}-inter PRIVATE grass-manage grass-gis)
    set_target_properties(grass-g-${command}-inter PROPERTIES
        OUTPUT_NAME g.${command}
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
    target_folder(grass-g-${command}-inter "General/Interactive")
endfunction()

add_grass_manage_menu(copy copy.cpp)
add_grass_manage_menu(list list.cpp)
add_grass_manage_menu(rename rename.cpp)
add_grass_manage_menu(remove remove.cpp)
