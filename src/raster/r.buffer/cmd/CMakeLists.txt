add_executable(grass-r-buffer
    execute.cpp
    find_dist.cpp
    init.cpp
    main.cpp
    parse_dist.cpp
    process_at.cpp
    process_left.cpp
    process_rite.cpp
    process_row.cpp
    read_map.cpp
    support.cpp
    write_map.cpp)
target_link_libraries(grass-r-buffer PRIVATE grass-gis)
set_target_properties(grass-r-buffer PROPERTIES
    OUTPUT_NAME r.buffer
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-buffer "Raster")
