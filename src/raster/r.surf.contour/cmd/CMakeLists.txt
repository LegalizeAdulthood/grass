add_executable(grass-r-surf-contour
    main.cpp add_in.cpp addpts.cpp find_con.cpp
    bseg_close.cpp bseg_get.cpp bseg_open.cpp bseg_put.cpp bseg_read.cpp bseg_write.cpp
    cseg_close.cpp cseg_get.cpp cseg_open.cpp cseg_put.cpp cseg_read.cpp cseg_write.cpp
    flag_clr_all.cpp flag_create.cpp flag_destroy.cpp flag_get.cpp flag_set.cpp flag_unset.cpp)
target_include_directories(grass-r-surf-contour PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-surf-contour PRIVATE grass-gis grass-segment)
set_target_properties(grass-r-surf-contour PROPERTIES
    OUTPUT_NAME r.surf.contour
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-surf-contour "Raster")
