add_library(grass-r-watershed-storage STATIC
    bseg_close.cpp
    bseg_get.cpp
    bseg_open.cpp
    bseg_put.cpp
    bseg_read.cpp
    bseg_write.cpp
    cseg_close.cpp
    cseg_get.cpp
    cseg_open.cpp
    cseg_put.cpp
    cseg_read.cpp
    cseg_write.cpp
    dseg_close.cpp
    dseg_get.cpp
    dseg_open.cpp
    dseg_put.cpp
    dseg_read.cpp
    dseg_write.cpp
    sseg_close.cpp
    sseg_get.cpp
    sseg_open.cpp
    sseg_put.cpp
)
target_include_directories(grass-r-watershed-storage PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-watershed-storage PUBLIC grass-gis grass-segment)
target_folder(grass-r-watershed-storage "Raster")

add_executable(grass-r-watershed-seg
    close_maps.cpp
    close_maps2.cpp
    def_basin.cpp
    do_astar.cpp
    do_cum.cpp
    find_pour.cpp
    haf_side.cpp
    init_vars.cpp
    main.cpp
    no_stream.cpp
    over_cells.cpp
    sg_factor.cpp
    slope_len.cpp
    split_str.cpp
    usage.cpp
)
target_link_libraries(grass-r-watershed-seg PRIVATE
    grass-r-watershed-storage grass-linkm)
set_target_properties(grass-r-watershed-seg PROPERTIES
    OUTPUT_NAME seg
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/water")
target_folder(grass-r-watershed-seg "Raster")
