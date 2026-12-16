include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-kappa
    calc_kappa.cpp
    main.cpp
    mask.cpp
    prt_hdr.cpp
    prt_label.cpp
    prt_mat.cpp
    stats.cpp
    sum.cpp)
target_process_features(grass-r-kappa)
target_link_libraries(grass-r-kappa PRIVATE grass-gis)
add_dependencies(grass-r-kappa grass-r-stats)
set_target_properties(grass-r-kappa PROPERTIES
    OUTPUT_NAME r.kappa
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-kappa "Raster")
