add_executable(grass-v-in-dxf
    add_arc.cpp add_bounds.cpp add_circle.cpp add_extents.cpp add_line.cpp
    add_point.cpp add_polyline.cpp check_ext.cpp close_layer.cpp debug.cpp
    entities.cpp find_lines.cpp header.cpp init_chars.cpp label_box.cpp main.cpp
    make_header.cpp open_layer.cpp reopen_layer.cpp which_layer.cpp)
target_link_libraries(grass-v-in-dxf PRIVATE grass-vect32 grass-gis)
set_target_properties(grass-v-in-dxf PROPERTIES
    OUTPUT_NAME v.in.dxf
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/cmd")
target_folder(grass-v-in-dxf "Vector")
