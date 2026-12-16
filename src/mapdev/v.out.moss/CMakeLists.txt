add_executable(grass-v-out-moss
    area_to_moss.cpp get_isle_xy.cpp line_to_moss.cpp pnt_to_moss.cpp
    prune_points.cpp site_to_moss.cpp store_points.cpp v.out.moss.cpp
    wr_moss_coor.cpp wr_moss_head.cpp)
target_link_libraries(grass-v-out-moss PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-v-out-moss PROPERTIES
    OUTPUT_NAME v.out.moss
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-v-out-moss "Vector")
