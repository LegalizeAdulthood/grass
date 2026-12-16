add_executable(grass-r-cross
    cats.cpp
    cross.cpp
    main.cpp
    renumber.cpp
    store.cpp
    tree.cpp)
target_link_libraries(grass-r-cross PRIVATE grass-gis)
set_target_properties(grass-r-cross PROPERTIES
    OUTPUT_NAME r.cross
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-cross "Raster")
