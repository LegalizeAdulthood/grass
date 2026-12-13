add_library(grass_datetime STATIC
    between.cpp
    copy.cpp
    same.cpp
    diff.cpp
    error.cpp
    format.cpp
    incr1.cpp
    incr2.cpp
    incr3.cpp
    local.cpp
    misc.cpp
    change.cpp
    scan.cpp
    sign.cpp
    type.cpp
    tz1.cpp
    tz2.cpp
    values.cpp)

target_include_directories(grass_datetime PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
if(UNIX)
    target_link_libraries(grass_datetime PRIVATE m)
endif()
target_folder(grass_datetime "Libraries")
