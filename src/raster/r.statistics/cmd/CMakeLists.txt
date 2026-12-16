include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-statistics
    main.cpp
    method_io.cpp
    o_adev.cpp
    o_average.cpp
    o_distrib.cpp
    o_kurt.cpp
    o_max.cpp
    o_median.cpp
    o_min.cpp
    o_mode.cpp
    o_sdev.cpp
    o_skew.cpp
    o_sum.cpp
    o_var.cpp
    read_stats.cpp
    write_rec.cpp)
target_process_features(grass-r-statistics)
target_link_libraries(grass-r-statistics PRIVATE grass-r-reclass-rules grass-gis)
add_dependencies(grass-r-statistics grass-r-stats)
set_target_properties(grass-r-statistics PROPERTIES
    OUTPUT_NAME r.statistics
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-statistics "Raster")
