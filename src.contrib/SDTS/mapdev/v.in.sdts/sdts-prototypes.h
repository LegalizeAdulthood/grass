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

#include <dig_atts.h>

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

int open_sdts_rfile(char *in_name, long *int_level, char *ice, char *ccs, FILE **fp);
int end_sdts_rfile(char *filename, FILE **fp);
int read_dd_rec(char *filename, FILE *fp, char *str, int *status);
int read_data_sfld(char *filename, FILE *fp, char *tag, char *leadid, char *str, long *str_len, int *status);
int check_data_sfld(char *filename, FILE *fp, char *tag, char *descr, char *fmt);
void put_err_mess(const char *err_str, int err_no);
void clear_err_mess();
int get_err_stat();
char * get_err_mess();
int conv_bits(const char *field);
void init_Sdts_info(struct Sdts_info *S_info);
struct Sdts_catd * alloc_Sdts_catd_rec(struct Sdts_info *S_info);
struct Sdts_manifold * alloc_Sdts_manifold_struct(struct Sdts_info *S_info);
void init_Sdts_att_ff_struct(struct att_ff_info *Att_FF_info);
void build_att_ff_file_struct(char *filename, struct att_ff_file **att_ff_ptr, int *num);
struct att_ff_file * alloc_att_ff_file(struct att_ff_file *att_ff_ptr, int *num);
int xfer(struct att_ff_info *A_F_info);
void display_att_ff(struct att_ff_info *Att_FF_info);
void display_info(struct Sdts_info *info, struct Sdts_globals *globals, struct Sdts_manifold *mfolds);
void display_summary_info(struct Sdts_info *info, struct Sdts_globals *globals, struct Sdts_manifold *mfolds);
int dump_ap_mod();
int read_stat_mod(char *filename);
int read_catd_mod();
int display_IDEN(char *filename);
int display_XREF(char *filename);
int display_SPDM(char *filename, struct Sdts_globals *globals);
struct db_table * lookup_db_table(char *modn);
struct db_table * lookup_and_add_db_table(char *modn);
int do_DDSH_module(struct Sdts_manifold *cur_mfold, struct Sdts_globals *globals);
int mfold_match(char * s1, char * s2);
struct Sdts_manifold * get_manifold_entry(char * mfold_name, char *domain_name, char *map_name, char *theme_name, struct Sdts_info *info);
struct Sdts_catd * find_module(char * mod_name, struct Sdts_info *info, char * compared_mod_name);
int get_manifolds(char *cats_fname, struct Sdts_info *info);
int check_partition(struct Sdts_info *info);
void display_manifold(struct Sdts_info *info, struct Sdts_globals *globals);
void display_manifold_obj_summary(struct Sdts_info *info, struct Sdts_globals *globals);
void complete_global_manifold(struct Sdts_info *info);
int _complete_global_manifold(char *cur_modstr, struct Sdts_info *info, int required);
void add_atid_to_tmp_list(char *atid, int count);
void build_attr_structs_from_tmp_list(char *obj_code, int obj_type, int atid_count, double att_x, double att_y);
int build__attr_structs(char *obj_code, char *attr_code, int obj_type, double att_x, double att_y);
void add_att_point_to_list(int cur_fid, char *obj_code, int obj_type, double att_x, double att_y);
void add_obj_attr_to_list(int cur_fid, char *obj_code, char *attr_code);
struct attr_pnt_list * alloc_attr_point_recs(struct attr_pnt_list *attr_pnt_list_ptr);
struct obj_attr_list * alloc_obj_attr_recs(struct obj_attr_list *obj_attr_list_ptr);
void add_attr_modn_to_list(char *attr_code);
int do_dig_atts(FILE *fp_att);
void build_ff_attr_structs(char *ff_code, char *attr_code, int obj_type);
void add_ff_attr_to_list(char *ff_code, char *attr_code);
struct ff_attr_list * alloc_ff_attr_recs(struct ff_attr_list *ff_attr_list_ptr);
void add_area_pnt_to_list(char *NA_code, char *PC_code, double att_x, double att_y);
struct area_pnt_list * alloc_area_pnt_recs(struct area_pnt_list *area_pnt_list_ptr);
int get_xy_from_area_pnt_list(char *pc_code, double *x, double *y);
void add_ff_elem_to_list(char *ff_code, char *elem_code);
struct ff_elem_list * alloc_ff_elem_recs(struct ff_elem_list *ff_elem_list_ptr);
void display_attr_pnt_list();
void display_area_pnt_list();
void display_obj_attr_list();
void display_ff_attr_list();
void display_ff_elem_list();
void display_obj_attr_modn_list();
void sort_obj_attr_list_by_attr();
void display_attr_obj_list();
int find_dup_attrs_in_attr_obj_list();
int find_objs_in_ff_elem_list(char *obj_code);
int get_obj_info_from_attr_obj_list(char *attr_code, long *fid, char *obj_code);
int determine_attr_schema(struct att_ff_info *Att_FF_info, int Multilayer_flag);
void write_attributes(struct Sdts_info *S_info, struct att_ff_info *Att_FF_info, char *sdts_prefix, char *base_name, char *dbpath, int Schema_type, int Multilayer_flag, int obj_link_only_flag);
void write_composites(char *sdts_prefix, char *dbpath);
void write_multilayer_attributes(struct Sdts_info *S_info, struct att_ff_info *Att_FF_info, int Schema_type, int obj_link_only, char *base_name, char *dbpath, char *sdts_prefix);
void write_singlelayer_attributes(struct att_ff_info *Att_FF_info, int Schema_type, int obj_link_only, char *vectname, char *dbpath, char *sdts_prefix);
void write_database_link_and_cats_tables(int Schema_type, struct Categories *cats, char *obj_linkname, char *dbpath, char *sdts_prefix);
void write_FF_attr_intersect(char *prefix, char *dbpath);
void write_FF_elem_intersect(char *prefix, char *dbpath);
void write_database_attr_tables(struct att_ff_info *Att_FF_info, int Schema_type, struct Categories *cats, char *dbpath, char *prefix, char *vectname, int obj_link_only);
int _write_database_attr_table(char *attr_code, char *attr_buf, FILE *fpout, struct Categories *cats, int active_schema, char *dbpath, int obj_link_only);
int attr_file_has_obj_links(char *modn);
void add_file_to_db_table_list(char *in_filename, int type, char *modn);
void convert_attr_string(char *frmts, char *string);
int do_NO_module(struct Sdts_manifold *cur_mfold, struct Sdts_globals *S_globals, struct Bounds *bounds, struct Map_info *Map, struct line_pnts *Points, int *Obj_num);
int do_NE_module(struct Sdts_manifold *cur_mfold, struct Sdts_globals *S_globals, struct Bounds *bounds, struct Map_info *Map, struct line_pnts *Points, int *Obj_num);
int do_LE_module(struct Sdts_manifold *cur_mfold, struct Sdts_globals *S_globals, struct Bounds *bounds, struct Map_info *Map, struct line_pnts *Points);
void get_min_max(int axis, int coord, struct Bounds *bounds);
void dig_write_line(struct Map_info *Map, struct line_pnts *Points, double *x, double *y, int n_coors, int type);
void dig_write_point(struct Map_info *Map, struct line_pnts *Points, double *x, double *y, int type);
int breakout_xy(double *coors, int n_coors, double **x, double **y);
int do_PC_module(struct Sdts_manifold *cur_mfold, struct Sdts_globals *S_globals, struct Bounds *bounds, struct Map_info *Map, struct line_pnts *Points);
int do_NA_module(struct Sdts_manifold *cur_mfold, struct Sdts_globals *S_globals, struct Bounds *bounds, struct Map_info *Map, struct line_pnts *Points, int *Obj_num);
int do_composites(struct att_ff_info *Att_FF_info);
int get_line_center(double *x, double *y, struct line_pnts *Points);
int get_boundary(struct Sdts_manifold *cur_mfold, struct Sdts_globals *S_globals, struct Bounds *bounds);
void init_areapoint();
int compute_areapoint(struct Sdts_LE *le, int cnt);
int setup_areapoint();
int make_db_scripts(char *db_path);
void doit(char *dig_name, char *catd_fname, char *dbpath, char *sdts_prefix);
int do_CATD_module(char *catd_fname, struct dig_head *head, struct Sdts_info *S_info);
int do_IDEN_module(struct Sdts_manifold *cur_mfold, struct Sdts_globals *S_globals);
int do_XREF_module(struct Sdts_manifold *cur_mfold, struct Sdts_globals *S_globals);
void check_projection(int proj);
void check_zone(int zone);
int do_IREF_module(struct Sdts_manifold *cur_mfold, struct Sdts_globals *S_globals);
int do_STAT_module(char *stat_fname, struct Sdts_info *info);
int get_mod_index(char *name);
void display_files(struct Sdts_info *S_info);
void display_manifolds(struct Sdts_info S_info);
void init_Sdts_globals(struct Sdts_globals *S_globals);
void display_globals(struct Sdts_globals S_globals, struct dig_head *head);
void make_dig_head(struct Sdts_globals *S_globals, char *sdts_prefix, struct Bounds *bounds, struct dig_head *head, struct Sdts_manifold *cur_mfold);
