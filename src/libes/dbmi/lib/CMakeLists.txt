add_library(grass-dbmi STATIC
    alloc.cpp
    c_add_col.cpp
    c_bindupdate.cpp
    c_close_cur.cpp
    c_closedb.cpp
    c_create_idx.cpp
    c_create_tab.cpp
    c_createdb.cpp
    c_delete.cpp
    c_deletedb.cpp
    c_desc_table.cpp
    c_drop_col.cpp
    c_drop_index.cpp
    c_drop_tab.cpp
    c_execute.cpp
    c_fetch.cpp
    c_finddb.cpp
    c_insert.cpp
    c_list_idx.cpp
    c_list_tabs.cpp
    c_listdb.cpp
    c_opendb.cpp
    c_openinsert.cpp
    c_openselect.cpp
    c_openupdate.cpp
    c_update.cpp
    c_version.cpp
    case.cpp
    column.cpp
    columnfmt.cpp
    connect.cpp
    cursor.cpp
    dbmscap.cpp
    dirent.cpp
    driver_process.cpp
    datetime.cpp
    error.cpp
    handle.cpp
    index.cpp
    interval.cpp
    isdir.cpp
    printtab.cpp
    rclsrule.cpp
    reclass.cpp
    ret_codes.cpp
    sqlCtype.cpp
    shutdown.cpp
    sqltype.cpp
    start.cpp
    string.cpp
    strip.cpp
    table.cpp
    token.cpp
    value.cpp
    valuefmt.cpp
    whoami.cpp
    xdr.cpp
    xdrchar.cpp
    xdrcolumn.cpp
    xdrdatetime.cpp
    xdrdouble.cpp
    xdrfloat.cpp
    xdrhandle.cpp
    xdrindex.cpp
    xdrint.cpp
    xdrprocedure.cpp
    xdrshort.cpp
    xdrstring.cpp
    xdrtable.cpp
    xdrtoken.cpp
    xdrvalue.cpp
    zero.cpp)
target_include_directories(grass-dbmi
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/private" "${PROJECT_BINARY_DIR}/include"
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_compile_definitions(grass-dbmi PRIVATE GRASS_EXECUTABLE_SUFFIX="${CMAKE_EXECUTABLE_SUFFIX}")
target_link_libraries(grass-dbmi PRIVATE grass-gis grass-xdr)


check_symbol_exists(CreateProcessA "windows.h" HAVE_CREATEPROCESS)
check_symbol_exists(fork "unistd.h" HAVE_FORK)
check_symbol_exists(pipe "unistd.h" HAVE_PIPE)
check_symbol_exists(waitpid "sys/wait.h" HAVE_WAITPID)

if(HAVE_CREATEPROCESS)
    target_compile_definitions(grass-dbmi PRIVATE HAVE_CREATEPROCESS)
elseif(HAVE_FORK AND HAVE_PIPE AND HAVE_WAITPID)
    target_compile_definitions(grass-dbmi PRIVATE HAVE_FORK_PIPE_TRANSPORT)
endif()

target_folder(grass-dbmi "Libraries")

add_library(grass-dbmi-driver STATIC
    d_add_col.cpp
    d_bindupdate.cpp
    d_close_cur.cpp
    d_closedb.cpp
    d_create_idx.cpp
    d_create_tab.cpp
    d_createdb.cpp
    d_delete.cpp
    d_deletedb.cpp
    d_desc_table.cpp
    d_drop_col.cpp
    d_drop_index.cpp
    d_drop_tab.cpp
    d_execute.cpp
    d_fetch.cpp
    d_finddb.cpp
    d_insert.cpp
    d_list_idx.cpp
    d_list_tabs.cpp
    d_listdb.cpp
    d_opendb.cpp
    d_openinsert.cpp
    d_openselect.cpp
    d_openupdate.cpp
    d_update.cpp
    d_version.cpp
    driver.cpp
    driver_state.cpp)
target_include_directories(grass-dbmi-driver PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/private"
    "${CMAKE_CURRENT_SOURCE_DIR}/../drivers"
    "${PROJECT_BINARY_DIR}/include")
target_link_libraries(grass-dbmi-driver PUBLIC grass-dbmi)

check_symbol_exists(umask "sys/stat.h" HAVE_UMASK)
if(HAVE_UMASK)
    target_compile_definitions(grass-dbmi-driver PRIVATE HAVE_UMASK)
endif()

target_folder(grass-dbmi-driver "Libraries")
