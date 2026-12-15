/*
* $Id$
*
*****************************************************************************
*
* MODULE:   	Grass Include Files
* AUTHOR(S):	Original author unknown - probably CERL
*   	    	Justin Hickey - Thailand - jhickey@hpcc.nectec.or.th
* PURPOSE:  	This file contains the prototypes for all the functions in the
*   	    	gis library (src/libes/gis).
* COPYRIGHT:    (C) 2000 by the GRASS Development Team
*
*               This program is free software under the GNU General Public
*   	    	License (>=v2). Read the file COPYING that comes with GRASS
*   	    	for details.
*
*****************************************************************************/

#ifndef GRASS_GISDEFS_H
#define GRASS_GISDEFS_H

/*============================= Include Files ==============================*/

/* none */

/*=========================== Constants/Defines ============================*/

/* none */

/*=========================== Typedefs/Structures ==========================*/

/* none */

/*============================== Prototypes ================================*/

#ifdef __cplusplus
extern "C" {
#endif

/* adj_cellhd.cpp */
char *G_adjust_Cell_head(struct Cell_head *header, int row_flag, int col_flag);

/* align_window.cpp */
char *G_align_window(struct Cell_head *window, struct Cell_head *reference);

/* alloc.cpp */
void *G_malloc(int bytes);
void *G_calloc(int count, int bytes);
void *G_realloc(void *buffer, int bytes);
void G_free(void *buffer);

/* alloc_cell.cpp */
int G_raster_size(RASTER_MAP_TYPE data_type);
CELL *G_allocate_cell_buf(void);
void *G_allocate_raster_buf(RASTER_MAP_TYPE data_type);
CELL *G_allocate_c_raster_buf(void);
FCELL *G_allocate_f_raster_buf(void);
DCELL *G_allocate_d_raster_buf(void);
char *G_allocate_null_buf(void);
unsigned char *G__allocate_null_bits(int columns);
int G__null_bitstream_size(int columns);

/* area.cpp */
int G_begin_cell_area_calculations(void);
double G_area_of_cell_at_row(int row);
int G_begin_polygon_area_calculations(void);
double G_area_of_polygon(double *x, double *y, int n);

/* area_ellipse.cpp */
int G_begin_zone_area_on_ellipsoid(double a, double e2, double s);
double G_darea0_on_ellipsoid(double lat);
double G_area_for_zone_on_ellipsoid(double north, double south);

/* area_poly1.cpp */
int G_begin_ellipsoid_polygon_area(double a, double e2);
double G_ellipsoid_polygon_area(double *lon, double *lat, int n);

/* area_poly2.cpp */
double G_planimetric_polygon_area(double *x, double *y, int n);

/* area_sphere.cpp */
int G_begin_zone_area_on_sphere(double r, double s);
double G_darea0_on_sphere(double lat);
double G_area_for_zone_on_sphere(double north, double south);

/* ascii_chk.cpp */
int G_ascii_check(char *text);

/* ask.cpp */
typedef int G_element_lister(char *name, char *mapset, char *title);

char *G_ask_new(const char *prompt, char *name, char *element, const char *description);
char *G_ask_new_ext(const char *prompt, char *name, char *element, const char *description,
                    const char *option, G_element_lister *lister);
char *G_ask_old(const char *prompt, char *name, char *element, const char *description);
char *G_ask_old_ext(const char *prompt, char *name, char *element, const char *description,
                    const char *option, G_element_lister *lister);
char *G_ask_any(const char *prompt, char *name, char *element, const char *description, int warn);
char *G_ask_any_ext(const char *prompt, char *name, char *element, const char *description,
                    int warn, const char *option, G_element_lister *lister);
char *G_ask_in_mapset(const char *prompt, char *name, char *element, const char *description);
char *G_ask_in_mapset_ext(const char *prompt, char *name, char *element, const char *description,
                          const char *option, G_element_lister *lister);
int G_set_ask_return_msg(const char *message);
char *G_get_ask_return_msg(void);

/* ask_cell.cpp */
char *G_ask_cell_new(char *prompt, char *name);
char *G_ask_cell_old(char *prompt, char *name);
char *G_ask_cell_in_mapset(char *prompt, char *name);
char *G_ask_cell_any(char *prompt, char *name);

/* ask_vctrs.cpp */
char *G_ask_vector_new(char *prompt, char *name);
char *G_ask_vector_old(char *prompt, char *name);
char *G_ask_vector_any(char *prompt, char *name);
char *G_ask_vector_in_mapset(char *prompt, char *name);

/* auto_mask.cpp */
int G__check_for_auto_masking(void);
int G_suppress_masking(void);
int G_unsuppress_masking(void);

/* bres_line.cpp */
int G_bresenham_line(int x0, int y0, int x1, int y1, int (*point)(int x, int y));

/* cats.cpp */
int G_read_cats(char *name, char *mapset, struct Categories *cats);
int G_read_raster_cats(char *name, char *mapset, struct Categories *cats);
int G_read_vector_cats(char *name, char *mapset, struct Categories *cats);
CELL G_number_of_cats(char *name, char *mapset);
CELL G__read_cats(char *element, char *name, char *mapset,
    struct Categories *cats, int full);
char *G_get_cats_title(struct Categories *cats);
char *G_get_raster_cats_title(struct Categories *cats);
char *G_get_cell_title(char *name, char *mapset);
char *G_get_dig_title(char *name, char *mapset);
char *G_get_cat(CELL category, struct Categories *cats);
char *G_get_c_raster_cat(CELL *cell, struct Categories *cats);
char *G_get_f_raster_cat(FCELL *cell, struct Categories *cats);
char *G_get_d_raster_cat(DCELL *cell, struct Categories *cats);
char *G_get_raster_cat(void *cell, struct Categories *cats, RASTER_MAP_TYPE data_type);
int G_unmark_raster_cats(struct Categories *cats);
int G_mark_c_raster_cats(CELL *row, int columns, struct Categories *cats);
int G_mark_f_raster_cats(FCELL *row, int columns, struct Categories *cats);
int G_mark_d_raster_cats(DCELL *row, int columns, struct Categories *cats);
int G_mark_raster_cats(void *row, int columns, struct Categories *cats,
    RASTER_MAP_TYPE data_type);
int G_rewind_raster_cats(struct Categories *cats);
char *G_get_next_marked_d_raster_cat(struct Categories *cats, DCELL *low,
    DCELL *high, long *count);
char *G_get_next_marked_c_raster_cat(struct Categories *cats, CELL *low,
    CELL *high, long *count);
char *G_get_next_marked_f_raster_cat(struct Categories *cats, FCELL *low,
    FCELL *high, long *count);
char *G_get_next_marked_raster_cat(struct Categories *cats, void *low, void *high,
    long *count, RASTER_MAP_TYPE data_type);
int G_set_cat(CELL category, char *label, struct Categories *cats);
int G_set_c_raster_cat(CELL *low, CELL *high, char *label, struct Categories *cats);
int G_set_f_raster_cat(FCELL *low, FCELL *high, char *label, struct Categories *cats);
int G_set_d_raster_cat(DCELL *low, DCELL *high, char *label, struct Categories *cats);
int G_set_raster_cat(void *low, void *high, char *label, struct Categories *cats,
    RASTER_MAP_TYPE data_type);
int G_write_cats(char *name, struct Categories *cats);
int G_write_raster_cats(char *name, struct Categories *cats);
int G_write_vector_cats(char *name, struct Categories *cats);
int G__write_cats(char *element, char *name, struct Categories *cats);
char *G_get_ith_d_raster_cat(struct Categories *cats, int index, DCELL *low, DCELL *high);
char *G_get_ith_f_raster_cat(struct Categories *cats, int index, void *low, void *high);
char *G_get_ith_c_raster_cat(struct Categories *cats, int index, void *low, void *high);
char *G_get_ith_raster_cat(struct Categories *cats, int index, void *low, void *high,
    RASTER_MAP_TYPE data_type);
int G_init_cats(CELL maximum, char *title, struct Categories *cats);
int G_init_raster_cats(char *title, struct Categories *cats);
int G_set_cats_title(char *title, struct Categories *cats);
int G_set_raster_cats_title(char *title, struct Categories *cats);
int G_set_cats_fmt(char *format, double m1, double a1, double m2, double a2,
    struct Categories *cats);
int G_set_raster_cats_fmt(char *format, double m1, double a1, double m2, double a2,
    struct Categories *cats);
int G_free_cats(struct Categories *cats);
int G_free_raster_cats(struct Categories *cats);
int G_copy_raster_cats(struct Categories *destination, struct Categories *source);
int G_number_of_raster_cats(struct Categories *cats);
int G_sort_cats(struct Categories *cats);

/* cell_stats.cpp */
int G_init_cell_stats(struct Cell_stats *stats);
int G_update_cell_stats(CELL *row, int count, struct Cell_stats *stats);
int G_find_cell_stat(CELL category, long *count, struct Cell_stats *stats);
int G_rewind_cell_stats(struct Cell_stats *stats);
int G_next_cell_stat(CELL *category, long *count, struct Cell_stats *stats);
int G_get_stats_for_null_value(long *count, struct Cell_stats *stats);
int G_free_cell_stats(struct Cell_stats *stats);

/* cellstats_eq.cpp */
int G_cell_stats_histo_eq(struct Cell_stats *stats, CELL old_min, CELL old_max,
    CELL new_min, CELL new_max, int use_zero,
    void (*func)(CELL low, CELL high, CELL value));

/* chop.cpp */
char *G_chop(char *line);

/* clear_scrn.c */
int G_clear_screen(void);

/* clicker.cpp */
int G_clicker (void);

/* closecell.cpp */
int G_close_cell(int fd);
int G_unopen_cell(int fd);
int G__write_fp_format(int fd);

/* color_asp.cpp */
int G_make_aspect_colors(struct Colors *colors, CELL min, CELL max);
int G_make_aspect_fp_colors(struct Colors *colors, DCELL min, DCELL max);
int G_add_aspect_colors(struct Colors *colors, CELL min, CELL max);

/* color_free.cpp */
int G_free_colors(struct Colors *colors);
int G__color_free_rules(struct _Color_Info_ *cp);
int G__color_free_lookup(struct _Color_Info_ *cp);
int G__color_free_fp_lookup(struct _Color_Info_ *cp);
int G__color_reset(struct Colors *colors);

/* color_get.cpp */
int G_get_color(CELL n, int *red, int *grn, int *blu, struct Colors *colors);
int G_get_raster_color(void *rast, int *red, int *grn, int *blu,
    struct Colors *colors, RASTER_MAP_TYPE map_type);
int G_get_c_raster_color(CELL *rast, int *red, int *grn, int *blu,
    struct Colors *colors);
int G_get_f_raster_color(FCELL *rast, int *red, int *grn, int *blu,
    struct Colors *colors);
int G_get_d_raster_color(DCELL *rast, int *red, int *grn, int *blu,
    struct Colors *colors);
int G_get_null_value_color(int *red, int *grn, int *blu, struct Colors *colors);
int G_get_default_color(int *red, int *grn, int *blu, struct Colors *colors);

/* color_grey.cpp */
int G_make_grey_scale_colors(struct Colors *colors, CELL min, CELL max);
int G_make_grey_scale_fp_colors(struct Colors *colors, double min, double max);
int G_make_grey_scale(struct Colors *colors, CELL min, CELL max);
int G_add_grey_scale_colors(struct Colors *colors, CELL min, CELL max);

/* color_byr.cpp */
int G_make_byr_colors(struct Colors *colors, CELL min, CELL max);
int G_make_byr_fp_colors(struct Colors *colors, DCELL min, DCELL max);
int G_add_byr_colors(struct Colors *colors, CELL min, CELL max);

/* color_gyr.cpp */
int G_make_gyr_colors(struct Colors *colors, CELL min, CELL max);
int G_make_gyr_fp_colors(struct Colors *colors, DCELL min, DCELL max);
int G_add_gyr_colors(struct Colors *colors, CELL min, CELL max);

/* color_hist.cpp */
int G_make_histogram_eq_colors(struct Colors *colors, struct Cell_stats *statf);
int G_make_histogram_log_colors(struct Colors *colors, struct Cell_stats *statf,
    int min, int max);

/* color_init.cpp */
int G_init_colors(struct Colors *colors);

/* color_insrt.cpp */
int G__insert_color_into_lookup(CELL cat, int red, int grn, int blu,
    struct _Color_Info_ *cp);

/* color_invrt.cpp */
int G_invert_colors(struct Colors *colors);

/* color_look.cpp */
int G_lookup_colors(CELL *cell, unsigned char *red, unsigned char *grn,
    unsigned char *blu, unsigned char *set, int n, struct Colors *colors);
int G_lookup_c_raster_colors(CELL *cell, unsigned char *red, unsigned char *grn,
    unsigned char *blu, unsigned char *set, int n, struct Colors *colors);
int G_lookup_raster_colors(void *raster, unsigned char *red, unsigned char *grn,
    unsigned char *blu, unsigned char *set, int n, struct Colors *colors,
    RASTER_MAP_TYPE map_type);
int G_lookup_f_raster_colors(FCELL *fcell, unsigned char *red, unsigned char *grn,
    unsigned char *blu, unsigned char *set, int n, struct Colors *colors);
int G_lookup_d_raster_colors(DCELL *dcell, unsigned char *red, unsigned char *grn,
    unsigned char *blu, unsigned char *set, int n, struct Colors *colors);
int G__lookup_colors(void *raster, unsigned char *red, unsigned char *grn,
    unsigned char *blu, unsigned char *set, int n, struct Colors *colors, int mod,
    int rules_only, RASTER_MAP_TYPE data_type);
int G__interpolate_color_rule(DCELL val, unsigned char *red, unsigned char *grn,
    unsigned char *blu, struct _Color_Rule_ *rule);

/* color_org.cpp */
int G__organize_colors(struct Colors *colors);

/* color_rain.cpp */
int G_make_rainbow_colors(struct Colors *colors, CELL min, CELL max);
int G_make_rainbow_fp_colors(struct Colors *colors, DCELL min, DCELL max);
int G_add_rainbow_colors(struct Colors *colors, CELL min, CELL max);

/* color_ramp.cpp */
int G_make_ramp_colors(struct Colors *colors, CELL min, CELL max);
int G_make_ramp_fp_colors(struct Colors *colors, DCELL min, DCELL max);
int G_make_color_ramp(struct Colors *colors, CELL min, CELL max);
int G_add_ramp_colors(struct Colors *colors, CELL min, CELL max);

/* color_rand.cpp */
int G_make_random_colors(struct Colors *colors, CELL min, CELL max);

/* color_range.cpp */
int G_set_color_range(CELL min, CELL max, struct Colors *colors);
int G_set_d_color_range(DCELL min, DCELL max, struct Colors *colors);
int G_get_color_range(CELL *min, CELL *max, struct Colors *colors);
int G_get_d_color_range(DCELL *min, DCELL *max, struct Colors *colors);

/* color_read.cpp */
int G_read_colors(char *name, char *mapset, struct Colors *colors);
int G_mark_colors_as_fp(struct Colors *colors);

/* color_rule.cpp */
int G_add_d_raster_color_rule(DCELL *val1, int r1, int g1, int b1, DCELL *val2,
    int r2, int g2, int b2, struct Colors *colors);
int G_add_f_raster_color_rule(FCELL *cat1, int r1, int g1, int b1, FCELL *cat2,
    int r2, int g2, int b2, struct Colors *colors);
int G_add_c_raster_color_rule(CELL *cat1, int r1, int g1, int b1, CELL *cat2, int r2,
    int g2, int b2, struct Colors *colors);
int G_add_raster_color_rule(void *val1, int r1, int g1, int b1, void *val2, int r2,
    int g2, int b2, struct Colors *colors, RASTER_MAP_TYPE data_type);
int G_add_color_rule(CELL cat1, int r1, int g1, int b1, CELL cat2, int r2, int g2,
    int b2, struct Colors *colors);
int G_add_modular_d_raster_color_rule(DCELL *val1, int r1, int g1, int b1,
    DCELL *val2, int r2, int g2, int b2, struct Colors *colors);
int G_add_modular_f_raster_color_rule(FCELL *val1, int r1, int g1, int b1,
    FCELL *val2, int r2, int g2, int b2, struct Colors *colors);
int G_add_modular_c_raster_color_rule(CELL *val1, int r1, int g1, int b1, CELL *val2,
    int r2, int g2, int b2, struct Colors *colors);
int G_add_modular_raster_color_rule(void *val1, int r1, int g1, int b1, void *val2,
    int r2, int g2, int b2, struct Colors *colors, RASTER_MAP_TYPE data_type);
int G_add_modular_color_rule(CELL cat1, int r1, int g1, int b1, CELL cat2, int r2,
    int g2, int b2, struct Colors *colors);

/* color_byg.cpp */
int G_make_byg_colors(struct Colors *colors, CELL min, CELL max);
int G_make_byg_fp_colors(struct Colors *colors, DCELL min, DCELL max);
int G_make_blue_yel_grn(struct Colors *colors, CELL min, CELL max);
int G_add_byg_colors(struct Colors *colors, CELL min, CELL max);


/* color_ryg.cpp */
int G_make_ryg_colors(struct Colors *colors, CELL min, CELL max);
int G_make_ryg_fp_colors(struct Colors *colors, DCELL min, DCELL max);
int G_make_red_yel_grn(struct Colors *colors, CELL min, CELL max);
int G_add_ryg_colors(struct Colors *colors, CELL min, CELL max);

/* color_set.cpp */
int G_set_color(CELL cat, int r, int g, int b, struct Colors *colors);
int G_set_d_color(DCELL val, int r, int g, int b, struct Colors *colors);
int G_set_null_value_color(int red, int grn, int blu, struct Colors *colors);
int G_set_default_color(int red, int grn, int blu, struct Colors *colors);

/* color_shift.cpp */
int G_shift_colors(int shift, struct Colors *colors);
int G_shift_d_colors(DCELL shift, struct Colors *colors);

/* color_wave.cpp */
int G_make_wave_colors(struct Colors *colors, CELL min, CELL max);
int G_make_wave_fp_colors(struct Colors *colors, DCELL min, DCELL max);
int G_make_color_wave(struct Colors *colors, CELL min, CELL max);
int G_add_wave_colors(struct Colors *colors, CELL min, CELL max);

/* color_write.cpp */
int G_write_colors(char *name, char *mapset, struct Colors *colors);
int G__write_colors(FILE *fd, struct Colors *colors);

/* commas.cpp */
int G_insert_commas(char *buf);
int G_remove_commas(char *buf);

/* copy.cpp */
int G_copy(void *destination, void *source, int count);

/* dalloc.c */
double *G_alloc_vector(int);
double **G_alloc_matrix(int, int);
float *G_alloc_fvector(int);
float **G_alloc_fmatrix(int, int);
int G_free_vector(double *);
int G_free_matrix(double **);
int G_free_fmatrix(float **);

/* date.cpp */
char *G_date(void);

/* datum.cpp */
int G_ask_datum_params(char *datumname, char *params);
int G_get_datum_by_name(const char *name);
int G_datum_shift(int n, double *dx, double *dy, double *dz);
int G_datum_parameters(int n, char *ellps, double *dx, double *dy, double *dz);
char *G_datum_name(int n);
char *G_datum_description(int n);
char *G_datum_ellipsoid(int n);
int G_get_datumparams_from_projinfo(struct Key_Value *projinfo, char *datumname, char *params);

/* distance.cpp */
int G_begin_distance_calculations(void);
double G_distance(double e1, double n1, double e2, double n2);
double G_distance_between_line_segments(double ax1, double ay1, double ax2, double ay2,
    double bx1, double by1, double bx2, double by2);
double G_distance_point_to_line_segment(double xp, double yp,
    double x1, double y1, double x2, double y2);

/* done_msg.c */
int G_done_msg(char *);

/* eigen_tools.c */
int G_tqli(double [], double [], int, double **);
void G_tred2(double **, int, double [], double []);

/* endian.cpp */
int G_is_little_endian(void);

/* env.cpp */
char *G_getenv(const char *name);
char *G__getenv(const char *name);
int G_setenv(const char *name, const char *value);
int G__setenv(const char *name, const char *value);
int G_unsetenv(const char *name);
int G__write_env(void);
char *G__env_name(int index);
int G__read_env(void);
int G__set_gisrc_file(const char *name);
char *G__get_gisrc_file(void);
int G__create_alt_env(void);
int G__switch_env(void);

/* error.cpp */
int G_fatal_error(const char *message, ...) __attribute__((format(printf,1,2),__noreturn__));
int G_warning(const char *message, ...) __attribute__((format(printf,1,2)));
int G_suppress_warnings(int flag);
int G_sleep_on_error(int flag);
int G_set_error_routine(int (*handler)(char *message, int fatal));
int G_unset_error_routine(void);

/* file_name.cpp */
char *G__file_name(char *path, char *element, char *name, char *mapset);

/* find_cell.cpp */
char *G_find_cell(char *name, char *mapset);
char *G_find_cell2(char *name, char *mapset);

/* find_file.cpp */
char *G_find_file(char *element, char *name, char *mapset);
char *G_find_file2(char *element, char *name, char *mapset);

/* find_vect.cpp */
char *G_find_vector(char *name, char *mapset);
char *G_find_vector2(char *name, char *mapset);

/* flate.cpp */
int G_zlib_compress(unsigned char *src, int src_sz, unsigned char *dst, int dst_sz);
int G_zlib_expand(unsigned char *src, int src_sz, unsigned char *dst, int dst_sz);
int G_zlib_write(int fd, unsigned char *src, int nbytes);
int G_zlib_read(int fd, int rbytes, unsigned char *dst, int nbytes);
int G_zlib_write_noCompress(int fd, unsigned char *src, int nbytes);

/* fork.c */
int G_fork(void);

/* format.cpp */
int G__check_format(int fd);
int G__read_row_ptrs(int fd);
int G__write_row_ptrs(int fd);

/* fpreclass.cpp */
void G_fpreclass_clear(struct FPReclass *r);
void G_fpreclass_reset(struct FPReclass *r);
int G_fpreclass_init(struct FPReclass *r);
void G_fpreclass_set_domain(struct FPReclass *r, DCELL dLow, DCELL dHigh);
void G_fpreclass_set_range(struct FPReclass *r, DCELL low, DCELL high);
int G_fpreclass_get_limits(struct FPReclass *r, DCELL *dMin, DCELL *dMax, DCELL *rMin,
    DCELL *rMax);
int G_fpreclass_nof_rules(struct FPReclass *r);
void G_fpreclass_get_ith_rule(struct FPReclass *r, int i, DCELL *dLow, DCELL *dHigh,
    DCELL *rLow, DCELL *rHigh);
void G_fpreclass_set_neg_infinite_rule(struct FPReclass *r, DCELL dLeft, DCELL c);
int G_fpreclass_get_neg_infinite_rule(struct FPReclass *r, DCELL *dLeft, DCELL *c);
void G_fpreclass_set_pos_infinite_rule(struct FPReclass *r, DCELL dRight, DCELL c);
int G_fpreclass_get_pos_infinite_rule(struct FPReclass *r, DCELL *dRight, DCELL *c);
void G_fpreclass_add_rule(struct FPReclass *r, DCELL dLow, DCELL dHigh, DCELL rLow,
    DCELL rHigh);
void G_fpreclass_reverse_rule_order(struct FPReclass *r);
DCELL G_fpreclass_get_cell_value(struct FPReclass *r, DCELL cellVal);
void G_fpreclass_perform_di(struct FPReclass *r, DCELL *dcell, CELL *cell, int n);
void G_fpreclass_perform_df(struct FPReclass *r, DCELL *dcell, FCELL *cell, int n);
void G_fpreclass_perform_dd(struct FPReclass *r, DCELL *dcell, DCELL *cell, int n);
void G_fpreclass_perform_fi(struct FPReclass *r, FCELL *fcell, CELL *cell, int n);
void G_fpreclass_perform_ff(struct FPReclass *r, FCELL *fcell, FCELL *cell, int n);
void G_fpreclass_perform_fd(struct FPReclass *r, FCELL *fcell, DCELL *cell, int n);
void G_fpreclass_perform_ii(struct FPReclass *r, CELL *icell, CELL *cell, int n);
void G_fpreclass_perform_if(struct FPReclass *r, CELL *icell, FCELL *cell, int n);
void G_fpreclass_perform_id(struct FPReclass *r, CELL *icell, DCELL *cell, int n);

/* geodesic.cpp */
int G_begin_geodesic_equation(double lon1, double lat1, double lon2, double lat2);
double G_geodesic_lat_from_lon(double lon);

/* geodist.cpp */
int G_begin_geodesic_distance(double a, double e2);
int G_set_geodesic_distance_lat1(double lat1);
int G_set_geodesic_distance_lat2(double lat2);
double G_geodesic_distance_lon_to_lon(double lon1, double lon2);
double G_geodesic_distance(double lon1, double lat1, double lon2, double lat2);

/* G_dump.cpp */
int G_dump(int fd);

/* get_cellhd.cpp */
int G_get_cellhd(char *name, char *mapset, struct Cell_head *cellhd);

/* get_datum.cpp */
int G_get_datum_parameters(double *a, double *e2, double *f, double *dx, double *dy, double *dz);
int G_get_datum_parameters7(double *a, double *e2, double *f, double *dx, double *dy,
    double *dz, double *rx, double *ry, double *rz, double *m);

/* get_datum_name.cpp */
int G_ask_datum_name(char *datumname, char *ellpsname);

/* get_ell_name.cpp */
int G_ask_ellipse_name(char *spheroid);

/* get_ellipse.cpp */
int G_get_ellipsoid_parameters(double *a, double *e2);
int G_get_spheroid_by_name(const char *name, double *a, double *e2, double *f);
int G_get_ellipsoid_by_name(const char *name, double *a, double *e2);
char *G_ellipsoid_name(int n);
char *G_ellipsoid_description(int n);

/* get_projinfo.cpp */
struct Key_Value *G_get_projunits(void);
struct Key_Value *G_get_projinfo(void);

/* get_projname.cpp */
int G_ask_proj_name(char *proj_id, char *proj_name);

/* get_row.cpp */
int G_get_map_row_nomask(int fd, CELL *buf, int row);
int G_get_raster_row_nomask(int fd, void *buf, int row, RASTER_MAP_TYPE data_type);
int G_get_c_raster_row_nomask(int fd, CELL *buf, int row);
int G_get_f_raster_row_nomask(int fd, FCELL *buf, int row);
int G_get_d_raster_row_nomask(int fd, DCELL *buf, int row);
int G_get_map_row(int fd, CELL *buf, int row);
int G_get_raster_row(int fd, void *buf, int row, RASTER_MAP_TYPE data_type);
int G_get_c_raster_row(int fd, CELL *buf, int row);
int G_get_f_raster_row(int fd, FCELL *buf, int row);
int G_get_d_raster_row(int fd, DCELL *buf, int row);
int G_get_null_value_row(int fd, char *flags, int row);

/* get_row_colr.cpp */
int G_get_raster_row_colors(int fd, int row, struct Colors *colors,
    unsigned char *red, unsigned char *grn, unsigned char *blu,
    unsigned char *nul);

/* get_window.cpp */
int G_get_window(struct Cell_head *window);
int G_get_default_window(struct Cell_head *window);
char *G__get_window(struct Cell_head *window, char *element, char *name, char *mapset);

/* getl.cpp */
int G_getl(char *buffer, int size, FILE *stream);

/* gets.cpp */
int G_gets(char *buffer);

/* gisbase.cpp */
char *G_gisbase(void);

/* gisdbase.cpp */
char *G_gisdbase(void);

/* gishelp.c */
int G_gishelp(char *, char *);

/* gisinit.cpp */
int G_gisinit(char *program);
int G_no_gisinit(void);
int G__check_gisinit(void);

#ifndef SWIGGING
/* grid_dist1.c */
double G_ellipsoid_grid_dist(double, double, double, double, double, double);

/* grid_dist2.c */
double G_ellipsoid_grid_dist(double, double, double, double, double, double);
#endif

/* histo_eq.cpp */
int G_histogram_eq(struct Histogram *histo, unsigned char **map, CELL *min, CELL *max);

/* histogram.cpp */
int G_init_histogram(struct Histogram *histogram);
int G_read_histogram(char *name, char *mapset, struct Histogram *histogram);
int G_write_histogram(char *name, struct Histogram *histogram);
int G_write_histogram_cs(char *name, struct Cell_stats *stats);
int G_make_histogram_cs(struct Cell_stats *stats, struct Histogram *histogram);
int G_get_histogram_num(struct Histogram *histogram);
CELL G_get_histogram_cat(int index, struct Histogram *histogram);
long G_get_histogram_count(int index, struct Histogram *histogram);
int G_free_histogram(struct Histogram *histogram);
int G_sort_histogram(struct Histogram *histogram);
int G_sort_histogram_by_count(struct Histogram *histogram);
int G_remove_histogram(char *name);
int G_add_histogram(CELL category, long count, struct Histogram *histogram);
int G_set_histogram(CELL category, long count, struct Histogram *histogram);
int G_extend_histogram(CELL category, long count, struct Histogram *histogram);
int G_zero_histogram(struct Histogram *histogram);

/* history.cpp */
int G_read_history(char *name, char *mapset, struct History *history);
int G_write_history(char *name, struct History *history);
int G_short_history(char *name, char *type, struct History *history);

/* home.cpp */
char *G_home(void);
char *G__home(void);

/* ialloc.c */
int *G_alloc_ivector(int);
int **G_alloc_imatrix(int, int);
int G_free_ivector(int *);
int G_free_imatrix(int **);

/* index.cpp */
char *G_index(char *text, int delimiter);
char *G_rindex(char *text, int delimiter);

/* init_map.cpp */
int G__random_d_initialize_0(int fd, int nofRows, int nofCols);
int G__random_f_initialize_0(int fd, int nofRows, int nofCols);

/* intersect.cpp */
int G_intersect_line_segments(double ax1, double ay1, double ax2, double ay2,
    double bx1, double by1, double bx2, double by2,
    double *ra, double *rb, double *x, double *y);

/* intr_char.c */
char G_intr_char(void);

/* key_value1.cpp */
struct Key_Value *G_create_key_value(void);
int G_set_key_value(const char *key, const char *value, struct Key_Value *pairs);
char *G_find_key_value(const char *key, struct Key_Value *pairs);
int G_free_key_value(struct Key_Value *pairs);

/* key_value2.cpp */
int G_fwrite_key_value(FILE *stream, struct Key_Value *pairs);
struct Key_Value *G_fread_key_value(FILE *stream);

/* key_value3.cpp */
int G_write_key_value_file(char *file, struct Key_Value *pairs, int *status);
struct Key_Value *G_read_key_value_file(char *file, int *status);

/* key_value4.cpp */
int G_update_key_value_file(char *file, char *key, char *value);
int G_lookup_key_value_from_file(char *file, const char *key, char value[], int size);

/* legal_name.cpp */
int G_legal_filename(char *name);

/* line_dist.cpp */
int G_set_distance_to_line_tolerance(double t);
double G_distance2_point_to_line(double x, double y,
    double x1, double y1, double x2, double y2);

/* list.cpp */
int G_set_list_hit_return(int flag);
int G_list_element(char *element, const char *description, char *mapset, G_element_lister *lister);

/* ll_format.cpp */
int G_lat_format(double latitude, char *buffer);
char *G_lat_format_string(void);
int G_lon_format(double longitude, char *buffer);
char *G_lon_format_string(void);
int G_llres_format(double resolution, char *buffer);
char *G_llres_format_string(void);
int G_lat_parts(double latitude, int *degrees, int *minutes, double *seconds, char *hemisphere);
int G_lon_parts(double longitude, int *degrees, int *minutes, double *seconds, char *hemisphere);

/* ll_scan.cpp */
int G_lat_scan(char *buffer, double *latitude);
int G_lon_scan(char *buffer, double *longitude);
int G_llres_scan(char *buffer, double *resolution);

/* location.cpp */
char *G_location_path(void);
char *G_location(void);
char *G__location_path(void);

/* lu.c */
int G_ludcmp(double **, int, int *, double *);
void G_lubksb(double **, int, int *, double []);

#ifndef SWIGGING
/* lzw.c */
unsigned char *lzw_decode(unsigned char *, unsigned int);
int lzw_expand(int (*)(), int (*)());
int G_lzw_nof_read_bytes(void);
int G_lzw_max_used_bits(void);
void G_lzw_set_bits(int);
int G_lzw_compress(unsigned char *, unsigned char *, int);
int G_lzw_expand(unsigned char *, unsigned char *, int);
int G_lzw_compress_count_only_array(unsigned char *, int);
int G_lzw_compress_count_only_file(int);
int G_lzw_write(int, unsigned char *, int);
int G_lzw_write_noCompress(int, unsigned char *, int);
int G_lzw_test_status(int);
int G_lzw_read2(int, unsigned char *, int, int);
int G_lzw_read(int, unsigned char *, int);
int G_lzw_transfer_compress(int, int, int);
int G_lzw_transfer_expand(int, int, int);
#endif

/* mach_name.cpp */
char *G__machine_name(void);

/* make_colr.c */
int G_make_colors(char *, char *, struct Colors *);

/* make_loc.c */
int G_make_location(char *, struct Cell_head *, struct Key_Value *, struct Key_Value *, FILE *);
int G_compare_projections( struct Key_Value *, struct Key_Value *, struct Key_Value *, struct Key_Value *);

/* mapcase.cpp */
char *G_tolcase(char *string);
char *G_toucase(char *string);

/* mapset.cpp */
char *G_mapset(void);
char *G__mapset(void);

/* mapset_msc.cpp */
int G__make_mapset_element(char *element);
int G__mapset_permissions(char *mapset);

/* mapset_nme.cpp */
char *G__mapset_name(int index);
int G__create_alt_search_path(void);
int G__switch_search_path(void);
int G_reset_mapsets(void);

/* mask_info.cpp */
char *G_mask_info(void);
int G__mask_info(char *name, char *mapset);

/* maskfd.cpp */
int G_maskfd(void);

/* myname.cpp */
char *G_myname(void);

/* named_colr.cpp */
int G_color_values(char *name, float *red, float *green, float *blue);
char *G_color_name(int index);

/* nl_to_spaces.cpp */
void G_newlines_to_spaces(char *text);

/* nme_in_mps.cpp */
int G__name_in_mapset(char *input, char *name, char *mapset);
int G__name_is_fully_qualified(char *input, char *name, char *mapset);
char *G_fully_qualified_name(char *name, char *mapset);

/* null_val.cpp */
void G__init_null_patterns(void);
void G__set_null_value(void *raster, int count, int null_is_zero,
    RASTER_MAP_TYPE data_type);
void G_set_null_value(void *raster, int count, RASTER_MAP_TYPE data_type);
void G_set_c_null_value(CELL *cells, int count);
void G_set_f_null_value(FCELL *cells, int count);
void G_set_d_null_value(DCELL *cells, int count);
int G_is_null_value(const void *raster, RASTER_MAP_TYPE data_type);
int G_is_c_null_value(const CELL *cell);
int G_is_f_null_value(const FCELL *cell);
int G_is_d_null_value(const DCELL *cell);
int G_insert_null_values(void *raster, char *null_row, int columns,
    RASTER_MAP_TYPE data_type);
int G_insert_c_null_values(CELL *cells, char *null_row, int columns);
int G_insert_f_null_values(FCELL *cells, char *null_row, int columns);
int G_insert_d_null_values(DCELL *cells, char *null_row, int columns);
int G__check_null_bit(unsigned char *flags, int bit, int columns);
int G__set_flags_from_01_random(char *zero_ones, unsigned char *flags,
    int column, int count, int columns);
int G__convert_01_flags(char *zero_ones, unsigned char *flags, int count);
int G__convert_flags_01(char *zero_ones, unsigned char *flags, int count);
int G__init_null_bits(unsigned char *flags, int columns);

/* open.cpp */
int G__open(char *element, char *name, char *mapset, int mode);
int G_open_new(char *element, char *name);
int G_open_old(char *element, char *name, char *mapset);
int G_open_update(char *element, char *name);
FILE *G_fopen_new(char *element, char *name);
FILE *G_fopen_old(char *element, char *name, char *mapset);
FILE *G_fopen_append(char *element, char *name);
FILE *G_fopen_modify(char *element, char *name);

/* opencell.cpp */
int G_open_cell_old(char *name, char *mapset);
int G__open_cell_old(char *name, char *mapset);
int G_open_cell_new(char *name);
int G_open_cell_new_random(char *name);
int G_open_cell_new_uncompressed(char *name);
int G_want_histogram(int flag);
int G_set_cell_format(int n);
int G_cellvalue_format(CELL v);
int G_open_fp_cell_new(char *name);
int G_open_fp_cell_new_uncompressed(char *name);
int G__reallocate_work_buf(int bytes_per_cell);
int G__reallocate_null_buf(void);
int G__reallocate_mask_buf(void);
int G__reallocate_temp_buf(void);
int G_set_fp_type(RASTER_MAP_TYPE map_type);
int G_open_raster_new(char *name, RASTER_MAP_TYPE wr_type);
int G_open_raster_new_uncompressed(char *name, RASTER_MAP_TYPE wr_type);
int G_set_quant_rules(int fd, struct Quant *quant);

/* parser.cpp */
int G_disable_interactive(void);
struct GModule *G_define_module(void);
struct Flag *G_define_flag(void);
struct Option *G_define_option(void);
int G_parser(int argc, char **argv);
int G_usage(void);
int G_usage_xml(void);
int G_usage_html(void);
void print_escaped_for_xml(FILE *stream, const char *text);
char *G_recreate_command(void);

/* percent.cpp */
int G_percent(int n, int d, int s);

/* plot.cpp */
int G_setup_plot(double top, double bottom, double left, double right,
    int (*move)(int x, int y), int (*cont)(int x, int y));
int G_plot_where_xy(double east, double north, int *x, int *y);
int G_plot_where_en(int x, int y, double *east, double *north);
int G_plot_point(double east, double north);
int G_plot_line(double east1, double north1, double east2, double north2);
int G_plot_line2(double east1, double north1, double east2, double north2);
int G_plot_polygon(double *x, double *y, int n);
int G_plot_area (double **xs, double **ys, int *rpnts, int rings);
int G_plot_fx(double (*f)(double east), double east1, double east2);

/* pole_in_poly.cpp */
int G_pole_in_polygon(double *x, double *y, int n);

/* popen.cpp */
FILE *G_popen(const char *command, const char *mode);
int G_pclose(FILE *stream);

/* progrm_nme.cpp */
char *G_program_name(void);
int G_set_program_name(const char *name);

/* proj1.cpp */
int G_projection(void);

/* proj2.cpp */
int G__projection_units(int n);
char *G__unit_name(int unit, int plural);
char *G__projection_name(int n);

/* proj3.cpp */
char *G_database_unit_name(int plural);
char *G_database_projection_name(void);
double G_database_units_to_meters_factor(void);
char *G_database_datum_name(void);
char *G_database_ellipse_name(void);

/* put_cellhd.cpp */
int G_put_cellhd(char *name, struct Cell_head *cellhd);

/* put_row.cpp */
int G_zeros_r_nulls(int zeros_r_nulls);
int G_put_map_row(int fd, CELL *buf);
int G_put_map_row_random(int fd, CELL *buf, int row, int col, int n);
int G__put_null_value_row(int fd, char *buf);
int G_put_raster_row(int fd, void *buf, RASTER_MAP_TYPE data_type);
int G_put_c_raster_row(int fd, CELL *buf);
int G_put_f_raster_row(int fd, FCELL *buf);
int G_put_d_raster_row(int fd, DCELL *buf);
int G__write_data(int fd, int row, int n);
int G__write_data_compressed(int fd, int row, int n);
int G__open_null_write(int fd);
int G__write_null_bits(int null_fd, unsigned char *flags, int row, int cols, int fd);

/* put_title.cpp */
int G_put_cell_title(char *name, char *title);

/* put_window.cpp */
int G_put_window(struct Cell_head *window);
int G__put_window(struct Cell_head *window, char *element, char *name);

/* putenv.c */
void G_putenv(const char *, const char *);

/* quant.cpp */
void G_quant_clear(struct Quant *quant);
void G_quant_free(struct Quant *quant);
int G__quant_organize_fp_lookup(struct Quant *quant);
int G_quant_init(struct Quant *quant);
int G_quant_is_truncate(struct Quant *quant);
int G_quant_is_round(struct Quant *quant);
int G_quant_truncate(struct Quant *quant);
int G_quant_round(struct Quant *quant);
int G_quant_get_limits(struct Quant *quant, DCELL *domain_min,
    DCELL *domain_max, CELL *category_min, CELL *category_max);
int G_quant_nof_rules(struct Quant *quant);
void G_quant_get_ith_rule(struct Quant *quant, int index, DCELL *domain_low,
    DCELL *domain_high, CELL *category_low, CELL *category_high);
void G_quant_set_neg_infinite_rule(struct Quant *quant, DCELL left, CELL cell);
int G_quant_get_neg_infinite_rule(struct Quant *quant, DCELL *left, CELL *cell);
void G_quant_set_pos_infinite_rule(struct Quant *quant, DCELL right, CELL cell);
int G_quant_get_pos_infinite_rule(struct Quant *quant, DCELL *right, CELL *cell);
void G_quant_add_rule(struct Quant *quant, DCELL domain_low, DCELL domain_high,
    CELL category_low, CELL category_high);
void G_quant_reverse_rule_order(struct Quant *quant);
CELL G_quant_get_cell_value(struct Quant *quant, DCELL value);
void G_quant_perform_d(struct Quant *quant, DCELL *input, CELL *output, int count);
void G_quant_perform_f(struct Quant *quant, FCELL *input, CELL *output, int count);
struct Quant_table *G__quant_get_rule_for_d_raster_val(struct Quant *quant,
    DCELL value);

/* quant_io.cpp */
int G__quant_import(char *name, char *mapset, struct Quant *quant);
int G__quant_export(char *name, char *mapset, struct Quant *quant);

/* quant_rw.cpp */
int G_truncate_fp_map(char *name, char *mapset);
int G_round_fp_map(char *name, char *mapset);
int G_quantize_fp_map(char *name, char *mapset, CELL min, CELL max);
int G_quantize_fp_map_range(char *name, char *mapset, DCELL fp_min, DCELL fp_max,
    CELL min, CELL max);
int G_write_quant(char *name, char *mapset, struct Quant *quant);
int G_read_quant(char *name, char *mapset, struct Quant *quant);

/* radii.cpp */
double G_meridional_radius_of_curvature(double lon, double a, double e2);
double G_transverse_radius_of_curvature(double lon, double a, double e2);
double G_radius_of_conformal_tangent_sphere(double lon, double a, double e2);

/* range.cpp */
int G__remove_fp_range(char *name);
int G_construct_default_range(struct Range *range);
int G_read_fp_range(char *name, char *mapset, struct FPRange *range);
int G_read_range(char *name, char *mapset, struct Range *range);
int G_write_range(char *name, struct Range *range);
int G_write_fp_range(char *name, struct FPRange *range);
int G_update_range(CELL value, struct Range *range);
int G_update_fp_range(DCELL value, struct FPRange *range);
int G_row_update_range(CELL *row, int count, struct Range *range);
int G__row_update_range(CELL *row, int count, struct Range *range, int ignore_zeros);
int G_row_update_fp_range(void *row, int count, struct FPRange *range,
    RASTER_MAP_TYPE data_type);
int G_init_range(struct Range *range);
int G_get_range_min_max(struct Range *range, CELL *min, CELL *max);
int G_init_fp_range(struct FPRange *range);
int G_get_fp_range_min_max(struct FPRange *range, DCELL *min, DCELL *max);

/* raster_type.cpp */
int G_raster_map_is_fp(char *name, char *mapset);
RASTER_MAP_TYPE G_raster_map_type(char *name, char *mapset);
RASTER_MAP_TYPE G__check_fp_type(char *name, char *mapset);

/* raster.cpp */
void *G_incr_void_ptr(void *ptr, int size);
int G_raster_cmp(void *left, void *right, RASTER_MAP_TYPE data_type);
int G_raster_cpy(void *destination, void *source, int count, RASTER_MAP_TYPE data_type);
int G_set_raster_value_c(void *raster, CELL value, RASTER_MAP_TYPE data_type);
int G_set_raster_value_f(void *raster, FCELL value, RASTER_MAP_TYPE data_type);
int G_set_raster_value_d(void *raster, DCELL value, RASTER_MAP_TYPE data_type);
CELL G_get_raster_value_c(void *raster, RASTER_MAP_TYPE data_type);
FCELL G_get_raster_value_f(void *raster, RASTER_MAP_TYPE data_type);
DCELL G_get_raster_value_d(void *raster, RASTER_MAP_TYPE data_type);

/* rd_cellhd.cpp */
char *G__read_Cell_head(FILE *stream, struct Cell_head *header, int is_cellhd);

/* reclass.cpp */
int G_is_reclass(char *name, char *mapset, char *parent, char *parent_mapset);
int G_is_reclassed_to(char *name, char *mapset, int *count, char ***maps);
int G_get_reclass(char *name, char *mapset, struct Reclass *reclass);
int G_free_reclass(struct Reclass *reclass);
int G_put_reclass(char *name, struct Reclass *reclass);

/* remove.cpp */
int G_remove(char *element, char *name);

/* rename.c */
int G_rename(char *, char *, char *);

/* rhumbline.cpp */
int G_begin_rhumbline_equation(double lon1, double lat1, double lon2, double lat2);
double G_rhumbline_lat_from_lon(double lon);

/* rm_colr.cpp */
int G_remove_colr(char *name);

/* set_window.cpp */
int G_get_set_window(struct Cell_head *window);
int G_set_window(struct Cell_head *window);

/* short_way.cpp */
int G_shortest_way(double *east1, double *east2);

/* sleep.c */
long sleep_ltp( double);
int time_ltp( double *);

/* sites.cpp */
int cleanse_string(char *);
char *next_att(char *);
char *G_ask_sites_old(char *prompt, char *name);
char *G_ask_sites_any(char *prompt, char *name);
char *G_ask_sites_in_mapset(char *prompt, char *name);
FILE *G_fopen_sites_old(char *name, char *mapset);
FILE *G_fopen_sites_new(char *name);
int G_get_site(FILE *fd, double *east, double *north, char **desc);
int G_put_site(FILE *fd, double east, double north, char *desc);

/* sites_title.cpp */
char *G_get_sites_title(char *name, char *mapset);

/* squeeze.cpp */
char *G_squeeze(char *line);

/* store.cpp */
char *G_store(const char *text);

/* strings.cpp */
char *G_strcpy(char *T, const char *F);
char *G_chrcpy(char *T, const char *F, int n);
char *G_strncpy(char *T, const char *F, int n);
char *G_strcat(char *T, const char *F);
char *G_chrcat(char *T, const char *F, int n);
char *G_strmov(char *T, const char *F);
char *G_chrmov(char *T, const char *F, int n);
int G_strcasecmp(const char *x, const char *y);
char *G_strstr(char *mainString, const char *subString);
char *G_strdup(const char *string);
char *G_strchg(char* bug, char character, char replacement);
char *G_str_replace(char* buffer, const char* old_str, const char* new_str);

/* strip.cpp */
int G_strip(char *buffer);

/* support.c */
#ifndef SWIGGING
int G_open_support_old(char *, char *, char *);
FILE *G_fopen_support_old(char *, char *, char *);
int G_open_support_new(char *, char *, char *);
FILE *G_fopen_support_new(char *, char *, char *);
int G__getsome (FILE *, char *, int, int, int);
#endif

/* svd.c */
int G_svdcmp(double **, int, int, double *, double **);
int G_svbksb(double **, double [], double **, int, int, double [], double []);
int G_svelim(double *, int);

/* system.c */
int G_system(char *);

/* tempfile.cpp */
char *G_tempfile(void);
char *G__tempfile(int pid);
int G__temp_element(char *element);

/* timestamp.cpp */
void G_init_timestamp(struct TimeStamp *timestamp);
void G_set_timestamp(struct TimeStamp *timestamp, DateTime *date);
void G_set_timestamp_range(struct TimeStamp *timestamp, DateTime *start, DateTime *end);
int G__read_timestamp(FILE *stream, struct TimeStamp *timestamp);
int G__write_timestamp(FILE *stream, struct TimeStamp *timestamp);
int G_get_timestamps(struct TimeStamp *timestamp, DateTime *start, DateTime *end, int *count);
int G_read_raster_timestamp(char *name, char *mapset, struct TimeStamp *timestamp);
int G_read_vector_timestamp(char *name, char *mapset, struct TimeStamp *timestamp);
int G_read_grid3_timestamp(char *name, char *mapset, struct TimeStamp *timestamp);
int G_write_raster_timestamp(char *name, struct TimeStamp *timestamp);
int G_write_vector_timestamp(char *name, struct TimeStamp *timestamp);
int G_write_grid3_timestamp(char *name, struct TimeStamp *timestamp);
int G_format_timestamp(struct TimeStamp *timestamp, char *buffer);
int G_scan_timestamp(struct TimeStamp *timestamp, char *buffer);
int G_remove_raster_timestamp(char *name);
int G_remove_vector_timestamp(char *name);
int G_remove_grid3_timestamp(char *name);

/* token.cpp */
char **G_tokenize(char *buf, char *delim);
int G_number_of_tokens(char **tokens);
int G_free_tokens(char **tokens);

/* trim_dec.cpp */
int G_trim_decimal(char *buffer);

/* unctrl.cpp */
char *G_unctrl(int character);

/* unix_socks.c */
#ifndef SWIGGING
char *G_sock_get_fname(char *);
int G_sock_exists(char *);
int G_sock_bind(char *);
int G_sock_listen(int, unsigned int);
int G_sock_accept(int);
int G_sock_connect(char *);
#endif

/* view.cpp */
int G_3dview_warning(int b);
int G_get_3dview_defaults(struct G_3dview *v, struct Cell_head *w);
int G_put_3dview(char *fname, char *mapset, struct G_3dview *View, struct Cell_head *Win);
int G_get_3dview(char *fname, char *mapset, struct G_3dview *View);

/* whoami.cpp */
char *G_whoami(void);

/* wind_2_box.cpp */
int G_adjust_window_to_box(struct Cell_head *source, struct Cell_head *destination, int rows, int cols);

/* wind_format.cpp */
int G_format_northing(double northing, char *buffer, int projection);
int G_format_easting(double easting, char *buffer, int projection);
int G_format_resolution(double resolution, char *buffer, int projection);

/* wind_limits.cpp */
int G_limit_east(double *east, int projection);
int G_limit_west(double *west, int projection);
int G_limit_north(double *north, int projection);
int G_limit_south(double *south, int projection);

/* wind_overlap.cpp */
int G_window_overlap(struct Cell_head *window, double north, double south, double east, double west);
double G_window_percentage_overlap(struct Cell_head *window, double north, double south,
                                   double east, double west);

/* wind_scan.cpp */
int G_scan_northing(char *buffer, double *northing, int projection);
int G_scan_easting(char *buffer, double *easting, int projection);
int G_scan_resolution(char *buffer, double *resolution, int projection);

/* window_map.c */
int G__create_window_mapping(int fd);
int G_row_repeat_nomask(int fd, int row);

/* window_map.cpp */
double G_northing_to_row(double north, struct Cell_head *window);
double G_adjust_east_longitude(double east, double west);
double G_adjust_easting(double east, struct Cell_head *window);
double G_easting_to_col(double east, struct Cell_head *window);
double G_row_to_northing(double row, struct Cell_head *window);
double G_col_to_easting(double col, struct Cell_head *window);
int G_window_rows(void);
int G_window_cols(void);
int G__init_window(void);

/* wr_cellhd.cpp */
int G__write_Cell_head(FILE *stream, struct Cell_head *header, int is_cellhd);

/* writ_zeros.cpp */
int G_write_zeros(int fd, long n);

/* yes.cpp */
int G_yes(const char *question, int default_answer);

/* zero.cpp */
int G_zero(void *buffer, int count);

/* zero_cell.cpp */
int G_zero_cell_buf(CELL *buf);
int G_zero_raster_buf(void *rast, RASTER_MAP_TYPE data_type);

/* zone.cpp */
int G_zone(void);

#ifdef __cplusplus
}
#endif

#endif /* GRASS_GISDEFS_H */
