add_executable(grass-r-topidx
    adjcellhd.cpp
    check_ready.cpp
    file_io.cpp
    main.cpp
    topidx.cpp
)
target_link_libraries(grass-r-topidx PRIVATE grass-gis grass-linkm)
set_target_properties(grass-r-topidx PROPERTIES
    OUTPUT_NAME r.topidx
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-topidx "Raster")

find_package(Perl QUIET)
if(PERL_FOUND)
    set(avgstats_script "${PROJECT_BINARY_DIR}/scripts/r.avgstats")
    configure_file(r.avgstats "${avgstats_script}" @ONLY NEWLINE_STYLE UNIX
        FILE_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
                         GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)
    add_custom_target(grass-r-avgstats ALL DEPENDS "${avgstats_script}")
    add_dependencies(grass-r-avgstats grass-r-stats)
    target_folder(grass-r-avgstats "Raster")
endif()
