add_library(grass-vect32 STATIC
    Vlib/close.cpp
    Vlib/constraint.cpp
    Vlib/get_area.cpp
    Vlib/header.cpp
    Vlib/init_head.cpp
    Vlib/level.cpp
    Vlib/level_two.cpp
    Vlib/line_struct.cpp
    Vlib/open.cpp
    Vlib/open1.cpp
    Vlib/open2.cpp
    Vlib/portable_io.cpp
    Vlib/poly.cpp
    Vlib/read.cpp
    Vlib/read1.cpp
    Vlib/read2.cpp
    Vlib/support.cpp
    Vlib/upgrade.cpp
    Vlib/rewind.cpp
    Vlib/window.cpp
    Vlib/write.cpp
    Vlib/x_point_io.cpp
    Vlib/x_rw_binary.cpp
    diglib/allocation.cpp
    diglib/attribute.cpp
    diglib/area.cpp
    diglib/bound_box.cpp
    diglib/calc_angl.cpp
    diglib/check_node.cpp
    diglib/chk_inside.cpp
    diglib/clock.cpp
    diglib/cont_lines.cpp
    diglib/debugf.cpp
    diglib/file_checks.cpp
    diglib/find_area.cpp
    diglib/format.cpp
    diglib/isle.cpp
    diglib/linecros.cpp
    diglib/line_dist.cpp
    diglib/load_plus.cpp
    diglib/map_to_head.cpp
    diglib/memory_io.cpp
    diglib/node_op.cpp
    diglib/old2new.cpp
    diglib/point_t_line.cpp
    diglib/point_t_area.cpp
    diglib/prune.cpp
    diglib/rw_ascii.cpp
    diglib/struct_alloc.cpp
    diglib/struct_copy.cpp
    diglib/unit_conv.cpp
    diglib/write_file.cpp
    diglib/portable.cpp
    diglib/portable2.cpp
    diglib/x_struct_io.cpp)
target_include_directories(grass-vect32
    PRIVATE "${PROJECT_BINARY_DIR}/include" "${CMAKE_CURRENT_SOURCE_DIR}/private"
        "${PROJECT_SOURCE_DIR}/src/include/vect"
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-vect32 PRIVATE grass-dig-atts grass-linkm grass-gis)
target_folder(grass-vect32 "Libraries")

add_subdirectory(libes)

install(TARGETS grass-vect32 ARCHIVE DESTINATION lib COMPONENT vector-core)
install(FILES
    "${PROJECT_SOURCE_DIR}/src/include/Vect.h"
    "${PROJECT_SOURCE_DIR}/src/include/colors.h"
    DESTINATION include COMPONENT vector-core)
install(DIRECTORY "${PROJECT_SOURCE_DIR}/src/include/vect"
    DESTINATION include COMPONENT vector-core FILES_MATCHING PATTERN "*.h")
