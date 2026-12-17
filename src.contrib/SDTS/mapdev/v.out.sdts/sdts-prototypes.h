#pragma once

#include <cctype>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include "gis.h"
#include "Vect.h"
#include "stc123.h"

#include "CC.h"
#include "config.h"
#if defined(HAVE_UNISTD_H)
#include <unistd.h>
#elif defined(HAVE_IO_H)
#include <io.h>
#ifndef W_OK
#define W_OK 2
#endif
#endif

inline int sdts_access(const char *path, int mode)
{
#if defined(HAVE_UNISTD_H)
    return access(path, mode);
#elif defined(HAVE_IO_H)
    return _access(path, mode);
#else
    (void)path;
    (void)mode;
    return -1;
#endif
}

struct cell_head;

void init_SDTS_proj_info();
void put_err_mess(const char *err_str, int err_no);
void clear_err_mess();
int get_err_stat();
char * get_err_mess();
char * spheroid_list();
int setup_ll_conv(char *zone_answer, char *spheroid_answer, char *spheroid_key, char s_flag);
void utm_to_ll(double east, double north, long *int_lat, long *int_lon, int zone);
int Open_sdtsfile(char *sdts_path, char *file_name, FILE **fp, char mode);
int open_sdtsfile(char *out_name, FILE **fp, char mode);
int end_sdtsfile(char *filename, FILE **fp);
int begin_sdts_ddr(char *filename, FILE *fpout);
int begin_data_rec(char *filename, FILE *fpout);
int end_data_rec(char *filename, FILE *fpout);
int end_dd_rec(char *filename, FILE *fpout);
void build_ddr_fldstr(char *ddr_str, char *name_str, char *label_str, char *fmt_str);
int write_dd_fld(char *filename, FILE *fpout, char *tag, char *name_str, char *label_str, char *fmt_str, int option);
int write_data_fld(char *filename, FILE *fpout, char *tag, char leadid, char *wr_str, long str_len, int option);
int write_SDTS_global_mods(struct Map_info *map, char *sdts_prefix, char *sdts_path, char *layer_name, int zone, int ll_input);
int write_SDTS_iden(struct Map_info *map, char *sdts_prefix, char *sdts_path);
int write_SDTS_iref(struct Map_info *map, char *sdts_prefix, char *sdts_path);
int write_SDTS_xref(struct Map_info *map, char *sdts_prefix, char *sdts_path);
int write_SDTS_spdm(struct Map_info *map, char *sdts_prefix, char *sdts_path);
int write_SDTS_catd(struct Map_info *map, char *sdts_prefix, char *sdts_path);
int write_SDTS_catx(struct Map_info *map, char *sdts_prefix, char *sdts_path);
int write_SDTS_cats(struct Map_info *map, char *sdts_prefix, char *sdts_path, char *layer_name);
int write_SDTS_stat(struct Map_info *map, char *sdts_prefix, char *sdts_path);
int write_SDTS_global_atts(struct Map_info *map, char *sdts_prefix, char *sdts_path, int zone, int ll_input);
int write_SDTS_quality_mods(char *sdts_prefix, char *sdts_path, char *layer_name);
int write_SDTS_dict_mods(struct Map_info *map, char *sdts_prefix, char *sdts_path, char *layer_name);
int write_dddf_mod(struct Map_info *map, char *sdts_prefix, char *sdts_path, int mod_id);
int write_ddom_mod(struct Map_info *map, char *sdts_prefix, char *sdts_path, int mod_id);
int write_ddsh_mod(struct Map_info *map, char *sdts_prefix, char *sdts_path, int mod_id);
void get_metadata(struct Map_info *map, int meta_flag, char *dig_name, char *mapset);
void read_metadata_from_user_metafile(FILE *fpin);
char * get_IDEN_DCDT();
char * get_IDEN_DAST(struct Map_info *map);
void get_grass_dddf_entry(char *tag, char *label, char *buf);
void get_grass_ddsh_entry(char *tag, char *label, char *buf);
void get_generated_dd_entries(struct Map_info *map, char *dig_name, char *mapset);
char * get_cats_maxlen(struct Map_info *map, char *dig_name, char *mapset);
void process_multi_line_metadata_entry(char *buf, int type);
int legal_SDTS_file_prefix(const char *s);
int write_quality_mod(char *sdts_prefix, char *sdts_path, int mod_id, char *current_layer);
void shuffle_dots(struct Map_info *map);
void line_swap(struct Map_info *map, int a, int b);
int write_SDTS_areas(struct Map_info *map, char *pc_name, char *pc_title, char *na_name, char *na_title, int ll_input, int zone);
int write_SDTS_le_and_ne(struct Map_info *map, char *le_name, char *le_title, char *ne_name, char *ne_title, int ll_input, int zone);
int is_lonely_node(struct Map_info *map, plus_t node);
int write_SDTS_nodes(struct Map_info *map, char *full_fname, char *fname, int ll_input, int zone);
int backup_and_write_atid(FILE *fpout, int lead_id, char *att_str);
int write_SDTS_atts(struct Map_info *map, char *full_fname, char *fname, int ll_input, int zone, char *vector_name, char *mapset);
int get_cats_struct(char *vector_name, char *vector_mapset, struct Categories *cats);
int write_LE_coords(FILE *fpout, int num, double *Xptr, double *Yptr, int zone, int final);
int backup_and_write_coords(FILE *fpout, int lead_id);
int write_NA_coords(FILE *fpout, double x, double y, int zone);
int write_NO_coords(FILE *fpout, double x, double y, int zone, int option2);
int write_EP_coords(FILE *fpout, int num, double *Xptr, double *Yptr, int zone);
int write_coords(FILE *fpout, double x, double y, int zone, int lead_id, int option1, int option2, char *tag);
void conv_bitfld(int i, unsigned char *b);
int sdts_build_polygon_with_line(struct Map_info *map, int first_line, P_AREA *Area);
int sdts_angle_next_poly_line(struct Map_info *map, int current_line, int direction);
double sdts_isle_in_area(struct Map_info *map, P_ISLE *pi);
void delete_poly(struct Map_info *map, int poly_num);
int sdts_new_isle2(struct Map_info *map, P_AREA *Area, plus_t area);
int sdts_new_area2(struct Map_info *map, P_AREA *Area, int att);
int build_all_polygons(struct Map_info *map);
int build_polygon(struct Map_info *map, int line);
double sdts_point_in_area(struct Map_info *map, double X, double Y, P_AREA *Area);
double sdts_x_intersect(double beg_x, double end_x, double beg_y, double end_y, double Y);
int sdts_in_area_bbox(P_AREA *Area, double x, double y);
double sdts_point_in_poly(double X, double Y, struct line_pnts *Points);
void debugf(const char *format, ...);
int export_transfer(char *dig_name, char *mapset, char *sdts_prefix, char *sdts_path, int ll_input, int zone, int meta_flag);
