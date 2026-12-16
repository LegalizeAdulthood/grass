add_executable(grass-r-spreadpath
    drawline.cpp
    insert.cpp
    main.cpp
    path_finder.cpp
)
target_include_directories(grass-r-spreadpath PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-spreadpath PRIVATE grass-gis grass-segment grass-linkm)
set_target_properties(grass-r-spreadpath PROPERTIES
    OUTPUT_NAME r.spreadpath
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-spreadpath "Raster")
