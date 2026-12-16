add_executable(grass-r-le-pixel
    cellclip.cpp
    driver.cpp
    input.cpp
    main.cpp
    texture.cpp
)
target_include_directories(grass-r-le-pixel PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-le-pixel PRIVATE grass-gis grass-vect32 grass-linkm)
set_target_properties(grass-r-le-pixel PROPERTIES
    OUTPUT_NAME r.le.pixel
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-le-pixel "Raster")
