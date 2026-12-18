add_library(grass-manage STATIC
    add_elem.cpp
    ask.cpp
    do_copy.cpp
    do_list.cpp
    do_remove.cpp
    do_rename.cpp
    empty.cpp
    file_transfer.cpp
    find.cpp
    get_len.cpp
    menu.cpp
    read_list.cpp
    show_elem.cpp
    sighold.cpp)
target_include_directories(grass-manage PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(grass-manage PRIVATE grass-gis)
target_folder(grass-manage "General")

configure_file(Element_List "${PROJECT_BINARY_DIR}/etc/element_list" COPYONLY)

install(FILES "${PROJECT_BINARY_DIR}/etc/element_list"
    DESTINATION etc COMPONENT raster-inference)
