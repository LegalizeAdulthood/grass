add_library(grass-imagery STATIC
    add_cov.cpp
    advance.cpp
    alloc.cpp
    ask_bands.cpp
    ask_colors.cpp
    ask_group.cpp
    ask_subgrp.cpp
    band_io.cpp
    ask.cpp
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
    loc_info.cpp
    ls_groups.cpp
    nfiles.cpp
    open.cpp
    percent.cpp
    points.cpp
    proj.cpp
    ref.cpp
    set_window.cpp
    sig.cpp
    sig2cats.cpp
    sigfile.cpp
    sigset.cpp
    sigsetfile.cpp
    tape_info.cpp
    target.cpp
    title.cpp
    v_exec.cpp
    var.cpp
    vask_group.cpp)
target_include_directories(grass-imagery
    PRIVATE "${PROJECT_BINARY_DIR}/include"
            "${PROJECT_SOURCE_DIR}/src/libes/gis/private/gis"
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-imagery PRIVATE grass-gmath grass-vask grass-gis)

include(CheckCXXSourceCompiles)
check_cxx_source_compiles([=[
    #include <sys/ioctl.h>
    #include <sys/mtio.h>

    static_assert(MTFSF != MTFSR);

    int main()
    {
        struct mtop command = {};
        command.mt_op = MTFSF;
        command.mt_count = 1;
        return ioctl(-1, MTIOCTOP, &command);
    }
]=] HAVE_TAPE_IOCTL)
if(HAVE_TAPE_IOCTL)
    target_compile_definitions(grass-imagery PRIVATE HAVE_TAPE_IOCTL)
endif()

target_folder(grass-imagery "Libraries")
