#ifndef _GRASS_GIS_LIB_
#include "gis.h"
#endif
#ifndef _GRASS_DISPLAY_LIB_
#define _GRASS_DISPLAY_LIB_

#ifdef __cplusplus
extern "C" {
#endif

/* clip.cpp */
int D_clip(double s, double n, double w, double e, double *x, double *y, double *c_x,
           double *c_y);
/* cnversions.cpp */
int D_do_conversions(struct Cell_head *window, int t, int b, int l, int r);
double D_get_u_to_d_xconv(void);
double D_get_u_to_d_yconv(void);
double D_get_u_west(void);
double D_get_u_east(void);
double D_get_u_north(void);
double D_get_u_south(void);
double D_get_a_west(void);
double D_get_a_east(void);
double D_get_a_north(void);
double D_get_a_south(void);
double D_get_d_west(void);
double D_get_d_east(void);
double D_get_d_north(void);
double D_get_d_south(void);
double D_u_to_a_row(double U_row);
double D_u_to_a_col(double U_col);
double D_a_to_d_row(double A_row);
double D_a_to_d_col(double A_col);
double D_u_to_d_row(double U_row);
double D_u_to_d_col(double U_col);
double D_d_to_u_row(double D_row);
double D_d_to_u_col(double D_col);
double D_d_to_a_row(double D_row);
double D_d_to_a_col(double D_col);
double D_get_ns_resolution(void);
double D_get_ew_resolution(void);
/* color_list.cpp */
char *D_color_list(void);
/* draw.cpp */
int D_set_clip_window(int Top, int Bottom, int Left, int Right);
int D_set_clip_window_to_map_window(void);
int D_cont_abs(int x, int y);
int D_cont_rel(int x, int y);
int D_move_abs(int x, int y);
int D_move_rel(int x, int y);
/* get_win.cpp */
int get_win_w_mouse(float *top, float *bottom, float *left, float *right);
/* ident_win.cpp */
int ident_win(char *cur_pad);
/* list.cpp */
int D_set_cell_name(char *name);
int D_get_cell_name(char *name);
int D_set_dig_name(char *name);
int D_get_dig_name(char *name);
int D_set_site_name(char *name);
int D_get_site_name(char *name);
int D_add_to_cell_list(char *name);
int D_get_cell_list(char ***list, int *count);
int D_add_to_dig_list(char *name);
int D_get_dig_list(char ***list, int *count);
int D_add_to_site_list(char *name);
int D_get_site_list(char ***list, int *count);
int D_add_to_list(char *string);
int D_get_list(char ***list, int *count);
int D_clear_window(void);
int D_claim_offset_is(int num);
int D_offset_is(int *num);
int D_set_erase_color(char *colorname);
int D_get_erase_color(char *colorname);
/* popup.cpp */
int D_popup(int back_colr, int text_colr, int div_colr, int top, int left,
            int percent_per_line, char *options[]);
/* raster.cpp */
int D_draw_raster(int A_row, void *array, struct Colors *colors,
                  RASTER_MAP_TYPE data_type);
int D_draw_d_raster(int A_row, DCELL *darray, struct Colors *colors);
int D_draw_f_raster(int A_row, FCELL *farray, struct Colors *colors);
int D_draw_c_raster(int A_row, CELL *carray, struct Colors *colors);
int D_draw_cell(int A_row, CELL *carray, struct Colors *colors);
int D_cell_draw_setup(int t, int b, int l, int r);
/* raster_rgb.cpp */
int D_draw_raster_RGB(int A_row, void *r_array, void *g_array, void *b_array,
                      struct Colors *r_colors, struct Colors *g_colors,
                      struct Colors *b_colors, RASTER_MAP_TYPE r_type,
                      RASTER_MAP_TYPE g_type, RASTER_MAP_TYPE b_type);
int D_draw_d_raster_RGB(int A_row, DCELL *r_array, DCELL *g_array, DCELL *b_array,
                        struct Colors *r_colors, struct Colors *g_colors,
                        struct Colors *b_colors);
int D_draw_f_raster_RGB(int A_row, FCELL *r_array, FCELL *g_array, FCELL *b_array,
                        struct Colors *r_colors, struct Colors *g_colors,
                        struct Colors *b_colors);
int D_draw_c_raster_RGB(int A_row, CELL *r_array, CELL *g_array, CELL *b_array,
                        struct Colors *r_colors, struct Colors *g_colors,
                        struct Colors *b_colors);
int D_draw_cell_RGB(int A_row, CELL *r_array, CELL *g_array, CELL *b_array,
                    struct Colors *r_colors, struct Colors *g_colors,
                    struct Colors *b_colors);
int D_cell_draw_setup_RGB(int t, int b, int l, int r);
int D_raster_of_type_RGB(void *r_raster, void *g_raster, void *b_raster, int ncols,
                         int nrows, struct Colors *r_colors, struct Colors *g_colors,
                         struct Colors *b_colors, RASTER_MAP_TYPE r_type,
                         RASTER_MAP_TYPE g_type, RASTER_MAP_TYPE b_type);
void D_set_colors_RGB(void);
/* raster2.cpp */
int D_set_overlay_mode(int n);
int D_set_colors(struct Colors *colors);
int D_reset_color(CELL cat, int r, int g, int b);
int D_color(CELL cat, struct Colors *colors);
int D_c_color(CELL cat, struct Colors *colors);
int D_d_color(DCELL val, struct Colors *colors);
int D_f_color(FCELL val, struct Colors *colors);
int D_color_of_type(void *raster, struct Colors *colors, RASTER_MAP_TYPE data_type);
int D_lookup_colors(CELL *raster, int ncols, struct Colors *colors);
int D_lookup_c_raster_colors(CELL *raster, int ncols, struct Colors *colors);
int D_lookup_f_raster_colors(FCELL *fraster, int *color_buf, int ncols,
                             struct Colors *colors);
int D_lookup_d_raster_colors(DCELL *draster, int *color_buf, int ncols,
                             struct Colors *colors);
int D_lookup_raster_colors(void *raster, int *color_buf, int ncols,
                           struct Colors *colors, RASTER_MAP_TYPE data_type);
int D_raster_of_type(void *raster, int ncols, int nrows, struct Colors *colors,
                     RASTER_MAP_TYPE data_type);
int D_raster(CELL *raster, int ncols, int nrows, struct Colors *colors);
int D_c_raster(CELL *raster, int ncols, int nrows, struct Colors *colors);
int D_f_raster(FCELL *fraster, int ncols, int nrows, struct Colors *colors);
int D_d_raster(DCELL *draster, int ncols, int nrows, struct Colors *colors);
int D_check_colormap_size(CELL min, CELL max, int *ncolors);
/* scan_dbl.cpp */
int D_scan_double(char *buf, double *f);
/* scan_float.cpp */
int D_scan_float(char *buf, float *f);
/* scan_int.cpp */
int D_scan_int(char *buf, int *f);
/* setup.cpp */
int D_setup(int clear);
/* tran_colr.cpp */
int D_translate_color(const char *str);
/* window.cpp */
int D_new_window(char *name, int t, int b, int l, int r);
int D_set_cur_wind(char *name);
int D_get_cur_wind(char *name);
int D_show_window(int color);
int D_get_screen_window(int *t, int *b, int *l, int *r);
int D_check_map_window(struct Cell_head *wind);
int D_reset_screen_window(int t, int b, int l, int r);
int D_timestamp(void);
int D_remove_window(void);
int D_erase_window(void);

#ifdef __cplusplus
}
#endif

#endif
