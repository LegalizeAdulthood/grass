add_library(grass-imagery STATIC
    eol.cpp
    find.cpp
    fopen.cpp
    georef.cpp
    group.cpp
    list_subgp.cpp
    nfiles.cpp
    open.cpp
    points.cpp
    proj.cpp
    ref.cpp
    target.cpp
    title.cpp)
target_include_directories(grass-imagery
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-imagery PRIVATE grass-gis)
target_folder(grass-imagery "Libraries")
