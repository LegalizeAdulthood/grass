add_executable(grass-r-le-patch
    driver.cpp
    input.cpp
    main.cpp
    patch.cpp
    trace.cpp
)
target_include_directories(grass-r-le-patch PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-le-patch PRIVATE grass-gis grass-vect32 grass-linkm)
set_target_properties(grass-r-le-patch PROPERTIES
    OUTPUT_NAME r.le.patch
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-le-patch "Raster")
