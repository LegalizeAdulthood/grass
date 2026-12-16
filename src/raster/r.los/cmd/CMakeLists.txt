add_executable(grass-r-los
    color_rnge.cpp delete.cpp main.cpp make_list.cpp make_point.cpp mark_pts.cpp
    pts_elim.cpp segment.cpp)
target_include_directories(grass-r-los PRIVATE
    "${PROJECT_BINARY_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src/libes/gis/private")
target_link_libraries(grass-r-los PRIVATE grass-gis grass-segment)
set_target_properties(grass-r-los PROPERTIES
    OUTPUT_NAME r.los
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-r-los "Raster")
