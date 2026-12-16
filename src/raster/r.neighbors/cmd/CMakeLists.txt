add_executable(grass-r-neighbors
    bufs.cpp
    c_ave.cpp
    c_divr.cpp
    c_intr.cpp
    c_max.cpp
    c_median.cpp
    c_min.cpp
    c_mode.cpp
    c_stddev.cpp
    c_sum.cpp
    c_var.cpp
    divr_cats.cpp
    gather.cpp
    intr_cats.cpp
    main.cpp
    null_cats.cpp
    readcell.cpp
    sort_cell.cpp)
target_link_libraries(grass-r-neighbors PRIVATE grass-gis)
set_target_properties(grass-r-neighbors PROPERTIES
    OUTPUT_NAME r.neighbors
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-neighbors "Raster")
