add_executable(grass-r-fill-dir
    main.cpp filldir.cpp dopolys.cpp wtrshed.cpp ppupdate.cpp tinf.cpp resolve.cpp)
target_include_directories(grass-r-fill-dir PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-fill-dir PRIVATE grass-gis)
set_target_properties(grass-r-fill-dir PROPERTIES
    OUTPUT_NAME r.fill.dir
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-fill-dir "Raster")
