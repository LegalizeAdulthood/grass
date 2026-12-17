add_executable(grass-m-dted-extract
    main.cpp extract.cpp error.cpp getargs.cpp io.cpp printgeo.cpp
    readtape.cpp round.cpp usage.cpp uhl.cpp write_hd.cpp zero_out.cpp)
target_include_directories(grass-m-dted-extract PRIVATE
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis" "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-m-dted-extract PRIVATE grass-dted-records grass-gis)
set_target_properties(grass-m-dted-extract PROPERTIES
    OUTPUT_NAME m.dted.extract
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-m-dted-extract "Miscellaneous")
