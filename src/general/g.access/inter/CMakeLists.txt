add_executable(grass-g-access
    main.cpp
    ask_perms.cpp
    exp_perms.cpp
    get_perms.cpp
    set_perms.cpp
    verify_perms.cpp)
target_link_libraries(grass-g-access PRIVATE grass-gis grass-vask)
set_target_properties(grass-g-access PROPERTIES
    OUTPUT_NAME g.access
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-g-access "General/Interactive")

grass_install_interactive(general-tools grass-g-access)
grass_install_frontends(general-tools g.access)
