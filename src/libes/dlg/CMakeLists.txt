add_library(grass-dlg STATIC
    ascii.cpp
    dlg_init.cpp
    dlg_read.cpp
    dlg_w_area.cpp
    dlg_w_hdr.cpp
    dlg_w_line.cpp
    dlg_w_node.cpp
    read_area.cpp
    read_area2.cpp
    read_line.cpp
    read_node.cpp
    read_write.cpp
    write_area.cpp
    write_line.cpp
    write_node.cpp)
target_include_directories(grass-dlg PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-dlg PRIVATE grass-gis)
target_folder(grass-dlg "Libraries")
