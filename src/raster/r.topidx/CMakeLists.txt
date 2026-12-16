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
