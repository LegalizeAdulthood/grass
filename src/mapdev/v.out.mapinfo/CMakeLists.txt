add_library(grass-mapinfo-header STATIC wr_mpinfo_head.cpp)
target_include_directories(grass-mapinfo-header PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_folder(grass-mapinfo-header "Vector")

add_executable(grass-v-out-mapinfo
    main.cpp
    area_to_mpinfo.cpp
    site_to_mpinfo.cpp
    wr_mpinfo_coor.cpp
    ../v.out.moss/prune_points.cpp)
target_link_libraries(grass-v-out-mapinfo PRIVATE grass-mapinfo-header grass-vect32 grass-gis)
set_target_properties(grass-v-out-mapinfo PROPERTIES
    OUTPUT_NAME v.out.mapinfo
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/etc/bin/inter$<0:>")
target_folder(grass-v-out-mapinfo "Vector")
