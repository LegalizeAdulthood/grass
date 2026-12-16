include("${PROJECT_SOURCE_DIR}/src/general/private/ProcessFeatures.cmake")

add_executable(grass-r-report
    main.cpp
    format.cpp
    header.cpp
    label.cpp
    maskinfo.cpp
    parse.cpp
    prt_report.cpp
    prt_unit.cpp
    report.cpp
    stats.cpp
    sums.cpp)
target_process_features(grass-r-report)
target_link_libraries(grass-r-report PRIVATE grass-gis)
add_dependencies(grass-r-report grass-r-stats)
set_target_properties(grass-r-report PROPERTIES
    OUTPUT_NAME r.report
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-report "Raster")
