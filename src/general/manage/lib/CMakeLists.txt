add_library(grass-manage STATIC
    add_elem.cpp
    do_remove.cpp
    empty.cpp
    get_len.cpp
    read_list.cpp
    sighold.cpp)
target_include_directories(grass-manage PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(grass-manage PRIVATE grass-gis)
target_folder(grass-manage "General")
