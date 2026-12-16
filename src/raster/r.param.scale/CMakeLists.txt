add_executable(grass-r-param-scale
    main.cpp interface.cpp open_files.cpp process.cpp write_cats.cpp write_cols.cpp
    find_normal.cpp disp_matrix.cpp nrutil.cpp param.cpp feature.cpp close_down.cpp)
target_link_libraries(grass-r-param-scale PRIVATE grass-gis grass-gmath)
set_target_properties(grass-r-param-scale PROPERTIES
    OUTPUT_NAME r.param.scale
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-param-scale "Raster")
