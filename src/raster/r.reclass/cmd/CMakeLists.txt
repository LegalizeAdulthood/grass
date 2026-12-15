add_executable(grass-r-reclass
    add_rule.cpp
    input.cpp
    main.cpp
    parse.cpp
    range.cpp
    reclass.cpp)
target_include_directories(grass-r-reclass PRIVATE "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-r-reclass PRIVATE grass-gis)
set_target_properties(grass-r-reclass PROPERTIES
    OUTPUT_NAME r.reclass
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-reclass "Raster")
