add_executable(grass-r-watershed-ram
    close_maps.cpp
    close_maps2.cpp
    def_basin.cpp
    do_astar.cpp
    do_cum.cpp
    find_pour.cpp
    flag_clr_all.cpp
    flag_create.cpp
    flag_destroy.cpp
    flag_get.cpp
    flag_set.cpp
    flag_unset.cpp
    haf_side.cpp
    init_vars.cpp
    main.cpp
    no_stream.cpp
    over_cells.cpp
    ramseg.cpp
    sg_factor.cpp
    slope_len.cpp
    split_str.cpp
    usage.cpp
)
target_link_libraries(grass-r-watershed-ram PRIVATE grass-gis grass-linkm)
set_target_properties(grass-r-watershed-ram PROPERTIES
    OUTPUT_NAME ram
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/water")
target_folder(grass-r-watershed-ram "Raster")
