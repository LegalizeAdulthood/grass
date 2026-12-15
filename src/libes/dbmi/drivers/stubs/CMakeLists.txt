add_library(grass-dbmi-stubs STATIC
    add_col.cpp
    bindupdate.cpp
    close_cursor.cpp
    closedb.cpp
    create_index.cpp
    create_table.cpp
    createdb.cpp
    delete.cpp
    deletedb.cpp
    desc_table.cpp
    drop_col.cpp
    drop_index.cpp
    drop_table.cpp
    execute.cpp
    fetch.cpp
    finddb.cpp
    finish.cpp
    init.cpp
    insert.cpp
    list_index.cpp
    list_tables.cpp
    listdb.cpp
    open_insert.cpp
    open_select.cpp
    open_update.cpp
    opendb.cpp
    update.cpp)
target_include_directories(grass-dbmi-stubs PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(grass-dbmi-stubs PUBLIC grass-dbmi)
target_folder(grass-dbmi-stubs "Libraries")
