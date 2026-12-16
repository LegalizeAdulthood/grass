add_executable(grass-r-in-ll
    main.cpp row_col.cpp sph.cpp geo_value.cpp scan_geo.cpp getargs.cpp value.cpp)
target_include_directories(grass-r-in-ll PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-in-ll PRIVATE grass-gis grass-coorcnv grass-rowio)
set_target_properties(grass-r-in-ll PROPERTIES
    OUTPUT_NAME r.in.ll
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-in-ll "Raster")
