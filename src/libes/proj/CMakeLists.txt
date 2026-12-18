include(CheckSymbolExists)
check_symbol_exists(strerror "string.h" HAVE_STRERROR)

add_library(grass-proj STATIC
    aasincos.cpp
    adjlon.cpp
    bch2bps.cpp
    bchgen.cpp
    biveval.cpp
    dmstor.cpp
    do_proj.cpp
    emess.cpp
    gen_cheb.cpp
    geocent.cpp
    geod_for.cpp
    geod_inv.cpp
    geod_set.cpp
    get_proj.cpp
    mk_cheby.cpp
    nad_cvt.cpp
    nad_init.cpp
    nad_intr.cpp
    p_series.cpp
    PJ_aea.cpp
    PJ_aeqd.cpp
    PJ_airy.cpp
    PJ_aitoff.cpp
    pj_apply_gridshift.cpp
    PJ_august.cpp
    pj_auth.cpp
    PJ_bacon.cpp
    PJ_bipc.cpp
    PJ_boggs.cpp
    PJ_bonne.cpp
    PJ_cass.cpp
    PJ_cc.cpp
    PJ_cea.cpp
    PJ_chamb.cpp
    PJ_collg.cpp
    PJ_crast.cpp
    pj_datum_set.cpp
    pj_datums.cpp
    PJ_denoy.cpp
    pj_deriv.cpp
    PJ_eck1.cpp
    PJ_eck2.cpp
    PJ_eck3.cpp
    PJ_eck4.cpp
    PJ_eck5.cpp
    pj_ell_set.cpp
    pj_ellps.cpp
    PJ_eqc.cpp
    PJ_eqdc.cpp
    pj_errno.cpp
    pj_factors.cpp
    PJ_fahey.cpp
    PJ_fouc_s.cpp
    pj_fwd.cpp
    PJ_gall.cpp
    PJ_gins8.cpp
    PJ_gn_sinu.cpp
    PJ_gnom.cpp
    PJ_goode.cpp
    PJ_hammer.cpp
    PJ_hatano.cpp
    PJ_imw_p.cpp
    pj_init.cpp
    pj_inv.cpp
    PJ_krovak.cpp
    PJ_labrd.cpp
    PJ_laea.cpp
    PJ_lagrng.cpp
    PJ_larr.cpp
    PJ_lask.cpp
    pj_latlong.cpp
    PJ_lcc.cpp
    pj_list.cpp
    PJ_loxim.cpp
    PJ_lsat.cpp
    pj_malloc.cpp
    PJ_mbt_fps.cpp
    PJ_mbtfpp.cpp
    PJ_mbtfpq.cpp
    PJ_merc.cpp
    PJ_mill.cpp
    pj_mlfn.cpp
    PJ_mod_ster.cpp
    PJ_moll.cpp
    PJ_mpoly.cpp
    pj_msfn.cpp
    PJ_nell.cpp
    PJ_nell_h.cpp
    PJ_nocol.cpp
    PJ_nsper.cpp
    PJ_nzmg.cpp
    PJ_ob_tran.cpp
    PJ_ocea.cpp
    PJ_oea.cpp
    PJ_omerc.cpp
    pj_open_lib.cpp
    PJ_ortho.cpp
    pj_param.cpp
    pj_phi2.cpp
    PJ_poly.cpp
    pj_pr_list.cpp
    PJ_putp2.cpp
    PJ_putp3.cpp
    PJ_putp4p.cpp
    PJ_putp5.cpp
    PJ_putp6.cpp
    pj_qsfn.cpp
    pj_release.cpp
    PJ_robin.cpp
    PJ_rpoly.cpp
    PJ_sconics.cpp
    PJ_somerc.cpp
    PJ_stere.cpp
    pj_strerrno.cpp
    PJ_sts.cpp
    PJ_tcc.cpp
    PJ_tcea.cpp
    PJ_tmerc.cpp
    PJ_tpeqd.cpp
    pj_transform.cpp
    pj_tsfn.cpp
    pj_units.cpp
    PJ_urm5.cpp
    PJ_urmfps.cpp
    pj_utils.cpp
    PJ_vandg.cpp
    PJ_vandg2.cpp
    PJ_vandg4.cpp
    PJ_wag2.cpp
    PJ_wag3.cpp
    PJ_wag7.cpp
    PJ_wink1.cpp
    PJ_wink2.cpp
    pj_zpoly1.cpp
    rtodms.cpp
    strtod.cpp
    vector1.cpp)
target_include_directories(grass-proj
    PRIVATE "${PROJECT_BINARY_DIR}/include"
    PUBLIC "${PROJECT_SOURCE_DIR}/src/include")
target_link_libraries(grass-proj PRIVATE grass-gis)
target_compile_definitions(grass-proj PRIVATE $<$<BOOL:${HAVE_STRERROR}>:HAVE_STRERROR>)
target_folder(grass-proj "Libraries")

add_executable(grass-nad2bin nad2bin.cpp)
target_include_directories(grass-nad2bin PRIVATE "${PROJECT_SOURCE_DIR}/src/include")
target_folder(grass-nad2bin "Libraries")

set(nad_directory "${PROJECT_BINARY_DIR}/etc/nad")
set(nad_tables FL MD TN WI WO alaska conus hawaii prvi stgeorge stlrnc stpaul)
set(nad_files)
foreach(table IN LISTS nad_tables)
    set(input "${CMAKE_CURRENT_SOURCE_DIR}/${table}.lla")
    set(output "${nad_directory}/${table}")
    add_custom_command(
        OUTPUT "${output}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${nad_directory}"
        COMMAND grass-nad2bin "${input}" "${output}.tmp"
        COMMAND "${CMAKE_COMMAND}" -E rename "${output}.tmp" "${output}"
        DEPENDS grass-nad2bin "${input}"
        VERBATIM)
    list(APPEND nad_files "${output}")
endforeach()
foreach(grid IN ITEMS ntv1_can.dat nzgd2kgrid0005.gsb)
    configure_file("${grid}" "${nad_directory}/${grid}" COPYONLY)
    list(APPEND nad_files "${nad_directory}/${grid}")
endforeach()
add_custom_target(grass-proj-grids DEPENDS ${nad_files})
add_dependencies(grass-proj grass-proj-grids)
target_folder(grass-proj-grids "Libraries")

install(TARGETS grass-proj ARCHIVE DESTINATION lib COMPONENT projection-core)
install(FILES
    "${PROJECT_SOURCE_DIR}/src/include/gprojects.h"
    "${PROJECT_SOURCE_DIR}/src/include/gproj_api.h"
    "${PROJECT_BINARY_DIR}/include/config.h"
    DESTINATION include COMPONENT projection-core)
install(FILES ${nad_files} DESTINATION etc/nad COMPONENT projection-core)
