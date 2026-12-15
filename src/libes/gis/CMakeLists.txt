add_library(grass-gis STATIC
    alloc.cpp
    env.cpp
    error.cpp
    getl.cpp
    gisbase.cpp
    home.cpp
    popen.cpp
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
    mapset.cpp
    mapset_msc.cpp
    mapset_nme.cpp
    nme_in_mps.cpp
    ask.cpp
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
    raster_type.cpp)
target_include_directories(grass-gis
    PRIVATE "${PROJECT_BINARY_DIR}/include"
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-gis PRIVATE grass-datetime)
target_compile_definitions(grass-gis PRIVATE USE_NLS=0)
target_folder(grass-gis "Libraries")
