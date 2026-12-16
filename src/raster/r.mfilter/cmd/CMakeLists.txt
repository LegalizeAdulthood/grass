add_executable(grass-r-mfilter
    main.cpp
    apply.cpp
    execute.cpp
    getfilt.cpp
    getrow.cpp
    perform.cpp
    uppercase.cpp)
target_include_directories(grass-r-mfilter PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-mfilter PRIVATE grass-gis grass-rowio)
set_target_properties(grass-r-mfilter PROPERTIES
    OUTPUT_NAME r.mfilter
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-mfilter "Raster")
