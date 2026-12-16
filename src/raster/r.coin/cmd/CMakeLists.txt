include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-coin
    check.cpp
    cmd_parms.cpp
    format.cpp
    inter.cpp
    main.cpp
    make_coin.cpp
    print_coin.cpp
    print_hdr.cpp
    prnt_entry.cpp
    totals.cpp)
target_process_features(grass-r-coin)
target_link_libraries(grass-r-coin PRIVATE grass-gis)
add_dependencies(grass-r-coin grass-r-stats)
set_target_properties(grass-r-coin PROPERTIES
    OUTPUT_NAME r.coin
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-coin "Raster")
