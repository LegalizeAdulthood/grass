add_library(grass-dbmi STATIC
    alloc.cpp
    case.cpp
    column.cpp
    columnfmt.cpp
    connect.cpp
    datetime.cpp
    error.cpp
    handle.cpp
    index.cpp
    interval.cpp
    printtab.cpp
    rclsrule.cpp
    sqlCtype.cpp
    sqltype.cpp
    string.cpp
    strip.cpp
    table.cpp
    value.cpp
    valuefmt.cpp
    zero.cpp)
target_include_directories(grass-dbmi
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/private"
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-dbmi PRIVATE grass-gis)
target_folder(grass-dbmi "Libraries")
