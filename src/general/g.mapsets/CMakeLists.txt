add_library(grass-mapsets STATIC
    dsply_maps.cpp
    dsply_path.cpp
    get_maps.cpp
    write_path.cpp)
target_link_libraries(grass-mapsets PRIVATE grass-gis)
target_folder(grass-mapsets "General")

add_executable(grass-g-mapsets main_cmd.cpp)
target_link_libraries(grass-g-mapsets PRIVATE grass-mapsets grass-gis)
set_target_properties(grass-g-mapsets PROPERTIES
    OUTPUT_NAME g.mapsets
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-g-mapsets "General")

add_executable(grass-g-mapsets-inter
    main_inter.cpp
    get_path.cpp
    scan_int.cpp
    set_path.cpp)
target_link_libraries(grass-g-mapsets-inter PRIVATE grass-mapsets grass-gis)
set_target_properties(grass-g-mapsets-inter PROPERTIES
    OUTPUT_NAME g.mapsets
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-g-mapsets-inter "General/Interactive")
