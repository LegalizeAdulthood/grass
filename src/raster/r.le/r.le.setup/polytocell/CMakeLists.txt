add_executable(grass-le-poly-to-bmif
    do_dots.cpp
    do_line.cpp
    find_area.cpp
    ply_t_bmif.cpp
    save_area.cpp
    wrte_recrd.cpp
    yadjust.cpp)
add_executable(grass-le-bmif-to-cell bmf_to_cll.cpp)
target_link_libraries(grass-le-bmif-to-cell PRIVATE grass-gis)
set_target_properties(grass-le-poly-to-bmif PROPERTIES OUTPUT_NAME poly_to_bmif)
set_target_properties(grass-le-bmif-to-cell PROPERTIES OUTPUT_NAME bmif_to_cell)
foreach(target IN ITEMS grass-le-poly-to-bmif grass-le-bmif-to-cell)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
    target_folder(${target} "Raster")
endforeach()
