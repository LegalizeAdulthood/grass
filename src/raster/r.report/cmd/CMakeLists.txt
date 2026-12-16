include(CheckCXXSymbolExists)
check_cxx_symbol_exists(posix_spawnp "spawn.h" HAVE_POSIX_SPAWNP)
check_cxx_symbol_exists(_spawnvp "process.h" HAVE_SPAWNVP)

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
target_include_directories(grass-r-report PRIVATE
    "${PROJECT_SOURCE_DIR}/src/general/private")
target_compile_definitions(grass-r-report PRIVATE
    GRASS_EXECUTABLE_SUFFIX="${CMAKE_EXECUTABLE_SUFFIX}"
    $<$<BOOL:${HAVE_POSIX_SPAWNP}>:HAVE_POSIX_SPAWNP>
    $<$<BOOL:${HAVE_SPAWNVP}>:HAVE_SPAWNVP>)
target_link_libraries(grass-r-report PRIVATE grass-gis)
add_dependencies(grass-r-report grass-r-stats)
set_target_properties(grass-r-report PROPERTIES
    OUTPUT_NAME r.report
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-report "Raster")
