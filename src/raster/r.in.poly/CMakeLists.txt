add_executable(grass-r-in-poly
    get_item.cpp
    getformat.cpp
    main.cpp
    poly2rast.cpp
    raster.cpp)
target_link_libraries(grass-r-in-poly PRIVATE grass-gis)
set_target_properties(grass-r-in-poly PROPERTIES
    OUTPUT_NAME r.in.poly
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-poly "Raster")
