add_executable(grass-r-series
    c_ave.cpp
    c_count.cpp
    c_divr.cpp
    c_max.cpp
    c_median.cpp
    c_min.cpp
    c_mode.cpp
    c_reg.cpp
    c_stddev.cpp
    c_sum.cpp
    c_var.cpp
    main.cpp
    sort_cell.cpp)
target_link_libraries(grass-r-series PRIVATE grass-gis)
set_target_properties(grass-r-series PROPERTIES
    OUTPUT_NAME r.series
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-series "Raster")
