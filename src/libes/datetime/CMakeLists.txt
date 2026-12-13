add_library(grass_datetime STATIC
    between.c
    copy.c
    same.c
    diff.c
    error.c
    format.c
    incr1.c
    incr2.c
    incr3.c
    local.c
    misc.c
    change.c
    scan.c
    sign.c
    type.c
    tz1.c
    tz2.c
    values.c)

set_target_properties(grass_datetime PROPERTIES
    C_STANDARD 17
    C_STANDARD_REQUIRED ON)
target_include_directories(grass_datetime PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
if(UNIX)
    target_link_libraries(grass_datetime PRIVATE m)
endif()
target_folder(grass_datetime "Libraries")
