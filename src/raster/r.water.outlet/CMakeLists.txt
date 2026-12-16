add_executable(grass-r-water-outlet
    flag_clr_all.cpp
    flag_create.cpp
    flag_destroy.cpp
    flag_get.cpp
    flag_set.cpp
    flag_unset.cpp
    legal.cpp
    main.cpp
    over_cells.cpp
    ramseg.cpp
)
target_link_libraries(grass-r-water-outlet PRIVATE grass-gis grass-linkm)
set_target_properties(grass-r-water-outlet PROPERTIES
    OUTPUT_NAME r.water.outlet
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-water-outlet "Raster")
