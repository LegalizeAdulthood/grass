/*	Alex Shevlakov sixote@yahoo.com 02/2000
*	function added to handle postgres queries
*/
#include "interface.h"
#include "nviz_callbacks.h"

int Nget_position_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nchange_twist_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nset_focus_real_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nset_focus_top_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nset_focus_gui_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nget_focus_gui_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nget_real_position_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nmove_to_real_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nget_fov_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nset_twist_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nget_twist_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nauto_draw_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Ndraw_all_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Ndraw_Narrow_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Ndraw_legend_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Ndelete_list_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nprint_keys_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nwrite_ppm_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nwrite_tif_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Nstart_zoom_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
int Noff_screen_cmd(Nv_data * data, Tcl_Interp * interp, int argc, char **argv);
/*  Tk_Tkspecial_waitCmd(), */

extern Tk_Window mainWindow;

int init_commands(Tcl_Interp * interp, Nv_data * data)
{
    /* Disabled security version of send */
/*  create_nviz_command<Tk_SendCmd>(interp, "send",
		    (ClientData) mainWindow, nullptr); */

    /* Scripting commands */
    create_nviz_command<SetScriptFile_Cmd>(interp, "Nv_set_script_file",
		      (ClientData) mainWindow, nullptr);
    create_nviz_command<SetState_Cmd>(interp, "Nv_set_script_state",
		      (ClientData) mainWindow, nullptr);
    create_nviz_command<CloseScripting_Cmd>(interp, "Nv_close_scripting",
		      (ClientData) mainWindow, nullptr);
    create_nviz_command<ScriptAddString_Cmd>(interp, "Nv_script_add_string",
		      (ClientData) mainWindow, nullptr);

    /* Add the cancel function command */
    create_nviz_command<Nset_cancel_func_cmd>(interp, "Nset_cancel_func",
		      (ClientData) mainWindow, nullptr);
    create_nviz_command<Nunset_cancel_func_cmd>(interp, "Nunset_cancel_func",
		      (ClientData) mainWindow, nullptr);

    /* Add the special tkwait command */
    /* REMOVED 26-Feb-2000 by Philip Warner. Replaced with an Idle handler */
/*
 *  create_nviz_command<Tk_Tkspecial_waitCmd>(interp, "tkspecial_wait",
 *		    (ClientData) mainWindow, nullptr);
 */

    /* Commands for handling logical names */
    create_nviz_command<Nliteral_from_logical_cmd>(interp, "Nliteral_from_logical", (ClientData) mainWindow,
		      nullptr);
    create_nviz_command<Nlogical_from_literal_cmd>(interp, "Nlogical_from_literal", (ClientData) mainWindow,
		      nullptr);

    /* Commands for generating lists of map objects */
    create_nviz_command<Nget_surf_list_cmd>(interp, "Nget_surf_list",
		      data, NULL);
    create_nviz_command<Nget_vect_list_cmd>(interp, "Nget_vect_list",
		      data, NULL);
    create_nviz_command<Nget_site_list_cmd>(interp, "Nget_site_list",
		      data, NULL);

    create_nviz_command<Nset_background_cmd>(interp, "Nbackground", data, NULL);
    create_nviz_command<Nresize_cmd>(interp, "Nresize", data, NULL);
    create_nviz_command<Nchange_position_cmd>(interp, "Nchange_position",
		      data, NULL);
    create_nviz_command<Nget_position_cmd>(interp, "Nget_position", data, NULL);
    create_nviz_command<Nchange_persp_cmd>(interp, "Nchange_persp", data, NULL);
    create_nviz_command<Nchange_twist_cmd>(interp, "Nchange_twist", data, NULL);
    create_nviz_command<Nchange_height_cmd>(interp, "Nchange_height", data,
		      NULL);
    create_nviz_command<Nget_first_exag_cmd>(interp, "Nget_first_exag", data,
		      NULL);
    create_nviz_command<Nget_height_cmd>(interp, "Nget_height", data, NULL);
    create_nviz_command<Nchange_exag_cmd>(interp, "Nchange_exag", data, NULL);
    create_nviz_command<Nfinish_cmd>(interp, "Ngl_finish", data, NULL);
    create_nviz_command<Nlights_cmd>(interp, "Nlights", data, NULL);
    create_nviz_command<Nnew_light_cmd>(interp, "Nnew_light", data, NULL);
    create_nviz_command<Ninit_view_cmd>(interp, "Ninit_view", data, NULL);
    create_nviz_command<Nlibinit_cmd>(interp, "Nlibinit", data, NULL);
    create_nviz_command<Nhas_transparency_cmd>(interp, "Nhas_transparency",
		      data, NULL);
    create_nviz_command<Ntransp_is_set_cmd>(interp, "Ntransp_is_set",
		      data, NULL);
    create_nviz_command<Nis_masked_cmd>(interp, "Nis_masked", data, NULL);
    create_nviz_command<Nget_def_color_cmd>(interp, "Nget_def_color", data,
		      NULL);
    create_nviz_command<Nclear_cmd>(interp, "Nclear", data, NULL);
    create_nviz_command<Nset_cancel_cmd>(interp, "Nset_cancel", data, NULL);
    create_nviz_command<Nget_cancel_cmd>(interp, "Nget_cancel", data, NULL);
    create_nviz_command<Nset_draw_cmd>(interp, "Nset_draw", data, NULL);
    create_nviz_command<Nready_draw_cmd>(interp, "Nready_draw", data, NULL);
    create_nviz_command<Ndone_draw_cmd>(interp, "Ndone_draw", data, NULL);
    create_nviz_command<Nnew_map_obj_cmd>(interp, "Nnew_map_obj", data, NULL);
    create_nviz_command<Nget_to_cmd>(interp, "Nget_to", data, NULL);
    create_nviz_command<Nget_from_cmd>(interp, "Nget_from", data, NULL);
    create_nviz_command<Nlook_here_cmd>(interp, "Nlook_here", data, NULL);
    create_nviz_command<Nhas_focus_cmd>(interp, "Nhas_focus", data, NULL);
    create_nviz_command<Nget_focus_cmd>(interp, "Nget_focus", data, NULL);
    create_nviz_command<Nset_focus_cmd>(interp, "Nset_focus", data, NULL);
    create_nviz_command<Nset_focus_real_cmd>(interp, "Nset_focus_real", data, NULL);
    create_nviz_command<Nset_focus_top_cmd>(interp, "Nset_focus_top", data,
		      NULL);
    create_nviz_command<Nset_focus_gui_cmd>(interp, "Nset_focus_gui", data,
		      NULL);
    create_nviz_command<Nget_focus_gui_cmd>(interp, "Nget_focus_gui", data,
		      NULL);
    create_nviz_command<Nget_real_position_cmd>(interp, "Nget_real_position", data,
		    NULL);
    create_nviz_command<Nset_focus_map_cmd>(interp, "Nset_focus_map", data,
		      NULL);
    create_nviz_command<Nset_no_focus_cmd>(interp, "Nset_no_focus", data, NULL);
    create_nviz_command<Nmove_to_cmd>(interp, "Nmove_to", data, NULL);
    create_nviz_command<Nmove_to_real_cmd>(interp, "Nmove_to_real", data, NULL);
    create_nviz_command<Nset_fov_cmd>(interp, "Nset_fov", data, NULL);
    create_nviz_command<Nget_fov_cmd>(interp, "Nget_fov", data, NULL);
    create_nviz_command<Nset_twist_cmd>(interp, "Nset_twist", data, NULL);
    create_nviz_command<Nget_twist_cmd>(interp, "Nget_twist", data, NULL);
    create_nviz_command<Nget_region_cmd>(interp, "Nget_region", data, NULL);
    create_nviz_command<Nget_point_on_surf_cmd>(interp, "Nget_point_on_surf",
		      data, NULL);
#ifdef HAVE_NVIZ_LEGACY_POSTGRES
    create_nviz_command<Nget_point_on_surf_pg_grass>(interp, "Nget_point_on_pg_grass", data, NULL);
    create_nviz_command<Nget_point_on_surf_pg_site>(interp, "Nget_point_on_pg_site", data, NULL);
#endif
    create_nviz_command<Nget_longdim_cmd>(interp, "Nget_longdim", data, NULL);
    create_nviz_command<Nget_zrange_cmd>(interp, "Nget_zrange", data, NULL);
    create_nviz_command<Nget_zextents_cmd>(interp, "Nget_zextents", data, NULL);
    create_nviz_command<Nget_exag_cmd>(interp, "Nget_exag", data, NULL);
    create_nviz_command<Nset_exag_cmd>(interp, "Nset_exag", data, NULL);
    create_nviz_command<Nquick_draw_cmd>(interp, "Nquick_draw", data, NULL);
    create_nviz_command<Nauto_draw_cmd>(interp, "Nauto_draw", data, NULL);
    create_nviz_command<Ndraw_all_cmd>(interp, "Ndraw_all", data, NULL);
    create_nviz_command<Nsurf_draw_all_cmd>(interp, "Nsurf_draw_all", data,
		      NULL);
    create_nviz_command<Nsurf_draw_one_cmd>(interp, "Nsurf_draw_one", data,
		      NULL);
    create_nviz_command<Nvect_draw_all_cmd>(interp, "Nvect_draw_all", data,
		      NULL);
    create_nviz_command<Nvect_draw_one_cmd>(interp, "Nvect_draw_one", data,
		      NULL);
    create_nviz_command<Nsite_draw_all_cmd>(interp, "Nsite_draw_all", data,
		      NULL);
    create_nviz_command<Nsite_draw_one_cmd>(interp, "Nsite_draw_one", data,
		      NULL);
    create_nviz_command<Ndraw_line_on_surf_cmd>(interp, "Ndraw_line_on_surf",
		      data, NULL);
    create_nviz_command<Ndraw_model_cmd>(interp, "Ndraw_model", data, NULL);
    create_nviz_command<Ndraw_wire_cmd>(interp, "Ndraw_wire", data, NULL);
    create_nviz_command<Ndraw_X_cmd>(interp, "Ndraw_X", data, NULL);
    create_nviz_command<Ndraw_Narrow_cmd>(interp, "Ndraw_Narrow", data, NULL);
    create_nviz_command<Ndraw_legend_cmd>(interp, "Ndraw_legend", data, NULL);
    create_nviz_command<Ndelete_list_cmd>(interp, "Ndelete_list", data, NULL);
    create_nviz_command<Ndone_draw_cmd>(interp, "Ndone_draw", data, NULL);
    create_nviz_command<Nready_draw_cmd>(interp, "Nready_draw", data, NULL);
    create_nviz_command<Nget_dist_along_surf_cmd>(interp, "Nget_dist_along_surf", data, NULL);
    create_nviz_command<Nget_cat_at_xy_cmd>(interp, "Nget_cat_at_xy", data,
		      NULL);
    create_nviz_command<Nget_val_at_xy_cmd>(interp, "Nget_val_at_xy", data,
		      NULL);
    create_nviz_command<Nset_light_to_view_cmd>(interp, "Nset_light_to_view",
		      data, NULL);
    create_nviz_command<Nset_SDsurf_cmd>(interp, "Nset_SDsurf", data, NULL);
    create_nviz_command<Nunset_SDsurf_cmd>(interp, "Nunset_SDsurf", data, NULL);
    create_nviz_command<Nset_SDscale_cmd>(interp, "Nset_SDscale", data, NULL);

    /* Keyframe Animation */
    create_nviz_command<Nset_interp_mode_cmd>(interp, "Nset_interp_mode",
		      data, NULL);
    create_nviz_command<Nset_tension_cmd>(interp, "Nset_tension", data, NULL);
    create_nviz_command<Nshowtension_start_cmd>(interp, "Nshowtension_start",
		      data, NULL);
    create_nviz_command<Nupdate_tension_cmd>(interp, "Nupdate_tension",
		      data, NULL);
    create_nviz_command<Nshowtension_stop_cmd>(interp, "Nshowtension_stop",
		      data, NULL);
    create_nviz_command<Nupdate_frames_cmd>(interp, "Nupdate_frames",
		      data, NULL);
    create_nviz_command<Nset_numsteps_cmd>(interp, "Nset_numsteps", data, NULL);
    create_nviz_command<Nclear_keys_cmd>(interp, "Nclear_keys", data, NULL);
    create_nviz_command<Nadd_key_cmd>(interp, "Nadd_key", data, NULL);
    create_nviz_command<Ndo_framestep_cmd>(interp, "Ndo_framestep", data, NULL);
    create_nviz_command<Nshow_path_cmd>(interp, "Nshow_path", data, NULL);
    create_nviz_command<Nshow_site_cmd>(interp, "Nshow_site", data, NULL);
    create_nviz_command<Nshow_vect_cmd>(interp, "Nshow_vect", data, NULL);
    create_nviz_command<Ndelete_key_cmd>(interp, "Ndelete_key", data, NULL);
    create_nviz_command<Nmove_key_cmd>(interp, "Nmove_key", data, NULL);
    create_nviz_command<Nprint_keys_cmd>(interp, "Nprint_keys", data, NULL);
    create_nviz_command<Nwrite_rgb_cmd>(interp, "Nwrite_rgb", data, NULL);
    create_nviz_command<Nwrite_ppm_cmd>(interp, "Nwrite_ppm", data, NULL);
    create_nviz_command<Nwrite_tif_cmd>(interp, "Nwrite_tif", data, NULL);
    create_nviz_command<Nstart_zoom_cmd>(interp, "Nstart_zoom", data, NULL);
    create_nviz_command<Noff_screen_cmd>(interp, "Noff_screen", data, NULL);

    /* Cutplane Junk */
    create_nviz_command<Ncutplane_obj_cmd>(interp, "Ncutplane_obj", data, NULL);
    create_nviz_command<Nnew_cutplane_obj_cmd>(interp, "Nnew_cutplane_obj",
		      data, NULL);
    create_nviz_command<Nnum_cutplane_obj_cmd>(interp, "Nnum_cutplane_obj",
		      data, NULL);
    create_nviz_command<Nset_current_cutplane_cmd>(interp, "Nset_current_cutplane", data, NULL);
    create_nviz_command<Nget_current_cutplane_cmd>(interp, "Nget_current_cutplane", data, NULL);
    create_nviz_command<Nget_cutplane_list_cmd>(interp, "Nget_cutplane_list",
		      data, NULL);
    create_nviz_command<Nset_fence_color_cmd>(interp, "Nset_fence_color", data,
		      NULL);
    create_nviz_command<Nget_fence_color_cmd>(interp, "Nget_fence_color", data,
		      NULL);
    create_nviz_command<Nget_xyrange_cmd>(interp, "Nget_xyrange", data, NULL);

    /* Miscellanious */
    create_nviz_command<Nsave_3dview_cmd>(interp, "Nsave_3dview", data, NULL);
    create_nviz_command<Nload_3dview_cmd>(interp, "Nload_3dview", data, NULL);
    create_nviz_command<Nplace_label_cmd>(interp, "Nplace_label", data, NULL);
    return TCL_OK;
}
