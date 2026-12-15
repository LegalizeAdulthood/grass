add_library(grass-imagery STATIC
    add_cov.cpp
    alloc.cpp
    c_assign.cpp
    c_begin.cpp
    c_clear.cpp
    c_distinct.cpp
    c_exec.cpp
    c_execmem.cpp
    c_means.cpp
    c_merge.cpp
    c_nclasses.cpp
    c_point.cpp
    c_reassign.cpp
    c_reclass.cpp
    c_sep.cpp
    c_sig.cpp
    c_sum2.cpp
    colors.cpp
    eol.cpp
    find.cpp
    fopen.cpp
    georef.cpp
    grey.cpp
    group.cpp
    histo_eq.cpp
    histo.cpp
    image.cpp
    list_subgp.cpp
    nfiles.cpp
    open.cpp
    points.cpp
    proj.cpp
    ref.cpp
    sig.cpp
    sig2cats.cpp
    sigset.cpp
    target.cpp
    title.cpp
    var.cpp)
target_include_directories(grass-imagery
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-imagery PRIVATE grass-gmath grass-gis)
target_folder(grass-imagery "Libraries")
