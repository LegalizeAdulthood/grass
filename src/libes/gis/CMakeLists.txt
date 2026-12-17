find_package(ZLIB REQUIRED)

include(CheckCXXSymbolExists)
check_cxx_symbol_exists(tcgetattr termios.h HAVE_TCGETATTR)
if(HAVE_TCGETATTR)
    set_source_files_properties(intr_char.cpp PROPERTIES COMPILE_DEFINITIONS HAVE_TCGETATTR)
endif()

check_cxx_symbol_exists(GetConsoleScreenBufferInfo windows.h HAVE_CONSOLE_SCREEN_BUFFER)
if(HAVE_CONSOLE_SCREEN_BUFFER)
    set_source_files_properties(clear_scrn.cpp PROPERTIES COMPILE_DEFINITIONS HAVE_CONSOLE_SCREEN_BUFFER)
endif()

check_cxx_symbol_exists(fork unistd.h HAVE_FORK)
check_cxx_symbol_exists(setpgid unistd.h HAVE_SETPGID)
if(HAVE_FORK AND HAVE_SETPGID)
    set_source_files_properties(fork.cpp PROPERTIES COMPILE_DEFINITIONS HAVE_FORK_AND_SETPGID)
endif()

add_library(grass-gis STATIC
    alloc.cpp
    env.cpp
    error.cpp
    getl.cpp
    gisbase.cpp
    home.cpp
    popen.cpp
    fork.cpp
    progrm_nme.cpp
    store.cpp
    strip.cpp
    whoami.cpp
    file_name.cpp
    find_cell.cpp
    find_file.cpp
    find_vect.cpp
    gisdbase.cpp
    legal_name.cpp
    location.cpp
    make_loc.cpp
    mapset.cpp
    mapset_msc.cpp
    mapset_nme.cpp
    nme_in_mps.cpp
    ask.cpp
    clear_scrn.cpp
    copy.cpp
    gets.cpp
    index.cpp
    list.cpp
    parser.cpp
    yes.cpp
    zero.cpp
    adj_cellhd.cpp
    align_window.cpp
    get_window.cpp
    key_value1.cpp
    key_value2.cpp
    key_value3.cpp
    key_value4.cpp
    ll_scan.cpp
    ll_format.cpp
    proj1.cpp
    put_window.cpp
    rd_cellhd.cpp
    trim_dec.cpp
    wind_2_box.cpp
    wind_format.cpp
    wind_limits.cpp
    wind_overlap.cpp
    wind_scan.cpp
    window_map.cpp
    wr_cellhd.cpp
    zone.cpp
    ascii_chk.cpp
    date.cpp
    history.cpp
    timestamp.cpp
    alloc_cell.cpp
    null_val.cpp
    quant.cpp
    raster_type.cpp
    quant_io.cpp
    quant_rw.cpp
    range.cpp
    raster.cpp
    cats.cpp
    cell_stats.cpp
    histogram.cpp
    nl_to_spaces.cpp
    color_asp.cpp
    color_byg.cpp
    color_byr.cpp
    color_free.cpp
    color_get.cpp
    color_grey.cpp
    color_gyr.cpp
    color_hist.cpp
    color_init.cpp
    color_insrt.cpp
    color_invrt.cpp
    color_look.cpp
    color_org.cpp
    color_rain.cpp
    color_ramp.cpp
    color_rand.cpp
    make_colr.cpp
    color_range.cpp
    color_read.cpp
    color_rule.cpp
    color_ryg.cpp
    color_set.cpp
    color_shift.cpp
    color_wave.cpp
    color_write.cpp
    named_colr.cpp
    flate.cpp
    get_cellhd.cpp
    reclass.cpp
    format.cpp
    gisinit.cpp
    open.cpp
    raster_buffers.cpp
    raster_window.cpp
    auto_mask.cpp
    closecell.cpp
    get_row.cpp
    get_row_colr.cpp
    init_map.cpp
    mach_name.cpp
    mask_info.cpp
    maskfd.cpp
    opencell.cpp
    put_cellhd.cpp
    put_row.cpp
    proj2.cpp
    remove.cpp
    rm_colr.cpp
    set_window.cpp
    tempfile.cpp
    writ_zeros.cpp
    zero_cell.cpp
    area.cpp
    area_ellipse.cpp
    area_poly1.cpp
    area_poly2.cpp
    area_sphere.cpp
    bres_line.cpp
    datum.cpp
    distance.cpp
    geo_init.cpp
    geodesic.cpp
    geodist.cpp
    get_datum.cpp
    get_datum_name.cpp
    get_ell_name.cpp
    get_ellipse.cpp
    get_projinfo.cpp
    get_projname.cpp
    intersect.cpp
    line_dist.cpp
    plot.cpp
    pole_in_poly.cpp
    proj3.cpp
    radii.cpp
    rhumbline.cpp
    short_way.cpp
    strings.cpp
    ask_cell.cpp
    ask_vctrs.cpp
    cellstats_eq.cpp
    chop.cpp
    clicker.cpp
    commas.cpp
    endian.cpp
    fpreclass.cpp
    G_dump.cpp
    histo_eq.cpp
    gishelp.cpp
    intr_char.cpp
    mapcase.cpp
    myname.cpp
    percent.cpp
    put_title.cpp
    readsites.cpp
    readsites_xyz.cpp
    sites.cpp
    sites_title.cpp
    squeeze.cpp
    token.cpp
    unctrl.cpp
    system.cpp
    view.cpp)
if(HAVE_UNIX_DOMAIN_SOCKETS)
    target_sources(grass-gis PRIVATE unix_socks.cpp)
endif()
target_include_directories(grass-gis
    PRIVATE "${PROJECT_BINARY_DIR}/include" "${CMAKE_CURRENT_SOURCE_DIR}/private"
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-gis PRIVATE grass-datetime grass-xdr ZLIB::ZLIB)
target_compile_definitions(grass-gis PRIVATE USE_NLS=0)
target_folder(grass-gis "Libraries")
