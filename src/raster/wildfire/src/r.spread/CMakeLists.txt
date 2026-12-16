add_executable(grass-r-spread
    collect_ori.cpp
    deleteHa.cpp
    fixHa.cpp
    get_minHa.cpp
    insert2Ha.cpp
    insertHa.cpp
    main.cpp
    pick_dist.cpp
    pick_ignite.cpp
    ram2out.cpp
    replaceHa.cpp
    select_linksB.cpp
    spot.cpp
    spread.cpp
)
target_link_libraries(grass-r-spread PRIVATE grass-gis grass-linkm)
set_target_properties(grass-r-spread PROPERTIES
    OUTPUT_NAME r.spread
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-spread "Raster")
