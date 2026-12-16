add_executable(grass-r-thin
    main.cpp
    io.cpp
    thin_lines.cpp)
target_include_directories(grass-r-thin PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-thin PRIVATE grass-gis grass-rowio)
set_target_properties(grass-r-thin PROPERTIES
    OUTPUT_NAME r.thin
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-thin "Raster")
