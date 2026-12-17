add_library(grass-fips123 STATIC
    a_toe.c bak_fld.c bak_rec.c bak_sfld.c beg_ddre.c beg_file.c
    beg_rec.c bld_fmt.c bld_lab.c bldadscr.c c_dddir.c c_ddlead.c
    c_drdir.c c_drlead.c ch_size.c chk_fld.c chk_nfld.c chk_nrec.c
    chk_nsfl.c chk_rec.c chk_sfld.c cki_nfld.c conv_cat.c del_dim.c
    del_fmt.c del_labs.c deldrval.c e_toa.c end_ddre.c end_file.c
    end_rec.c er_ddfld.c er_ddrec.c er_ddsfl.c free_lab.c g_order.c
    gbstr.c gdstr.c gsstr.c get_dim.c get_dval.c get_fmt.c
    get_lvl.c gfstr.c gint.c gstr.c gt_adscr.c i_toa.c
    incr_lab.c is_adscr.c is_intgr.c l_tos.c ld_ddrec.c ld_rec.c
    ld_tagp.c load_fld.c load_fmt.c load_lab.c out_fmt.c pop_rs.c
    push_rs.c r_dddir.c r_ddlead.c r_drdir.c r_drlead.c rd_ddfld.c
    rd_ddrec.c rd_ddsfl.c rd_fld.c rd_rec.c rd_sfld.c ret_dv.c
    ret_fv.c ret_matc.c ret_pdm.c rt_pvfld.c rt_pvsfl.c s_tol.c
    set_stat.c setup_lb.c stc_empt.c stor_dv.c str_tok.c uld_ddre.c
    uld_rec.c v_ddtag.c v_drtag.c wint.c wr_ddfld.c wr_ddrec.c
    wr_ddsfl.c wr_fld.c wr_rec.c wr_sfld.c fips_bsd.c
)
set_target_properties(grass-fips123 PROPERTIES C_STANDARD 90 C_STANDARD_REQUIRED ON)
target_include_directories(grass-fips123 PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/f123inc")
target_folder(grass-fips123 "Libraries/Contributed")
