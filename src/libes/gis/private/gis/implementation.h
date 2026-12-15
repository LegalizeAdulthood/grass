#ifndef GRASS_GIS_IMPLEMENTATION_H
#define GRASS_GIS_IMPLEMENTATION_H

#include "gis.h"

#ifdef __cplusplus
extern "C" {
#endif

char *G_get_gisrc_file(void);
char *G_internal_mapset(void);
char *G_internal_unit_name(int unit, int plural);
int G_check_for_auto_masking(void);
int G_check_format(int fd);
int G_check_gisinit(void);
int G_check_null_bit(unsigned char *flags, int bit, int columns);
int G_color_free_fp_lookup(struct _Color_Info_ *cp);
int G_color_free_lookup(struct _Color_Info_ *cp);
int G_color_free_rules(struct _Color_Info_ *cp);
int G_color_reset(struct Colors *colors);
int G_convert_01_flags(char *zero_ones, unsigned char *flags, int count);
int G_convert_flags_01(char *zero_ones, unsigned char *flags, int count);
int G_create_window_mapping(int fd);
int G_init_null_bits(unsigned char *flags, int columns);
int G_init_window(void);
int G_insert_color_into_lookup(CELL cat, int red, int grn, int blu,
    struct _Color_Info_ *cp);
int G_internal_lookup_colors(void *raster, unsigned char *red, unsigned char *grn,
    unsigned char *blu, unsigned char *set, int n, struct Colors *colors, int mod,
    int rules_only, RASTER_MAP_TYPE data_type);
int G_internal_mask_info(char *name, char *mapset);
int G_internal_organize_colors(struct Colors *colors);
int G_internal_quant_import(char *name, char *mapset, struct Quant *quant);
int G_internal_quant_organize_fp_lookup(struct Quant *quant);
int G_internal_random_d_initialize_0(int fd, int nofRows, int nofCols);
int G_internal_random_f_initialize_0(int fd, int nofRows, int nofCols);
int G_internal_row_update_range(CELL *row, int count, struct Range *range, int ignore_zeros);
int G_interpolate_color_rule(DCELL val, unsigned char *red, unsigned char *grn,
    unsigned char *blu, struct _Color_Rule_ *rule);
int G_name_in_mapset(char *input, char *name, char *mapset);
int G_open_cell_without_mask_check(char *name, char *mapset);
int G_open_null_write(int fd);
int G_open(char *element, char *name, char *mapset, int mode);
int G_put_null_value_row(int fd, char *buf);
int G_quant_export(char *name, char *mapset, struct Quant *quant);
int G_read_row_ptrs(int fd);
int G_read_timestamp_stream(FILE *stream, struct TimeStamp *timestamp);
int G_remove_fp_range(char *name);
int G_reserve_mask_buffer(void);
int G_reserve_null_buffer(void);
int G_reserve_temp_buffer(void);
int G_reserve_work_buffer(int bytes_per_cell);
int G_set_flags_from_01_random(char *zero_ones, unsigned char *flags,
    int column, int count, int columns);
int G_set_gisrc_file(const char *name);
int G_write_data_compressed(int fd, int row, int n);
int G_write_data(int fd, int row, int n);
int G_write_fp_format(int fd);
int G_write_row_ptrs(int fd);
RASTER_MAP_TYPE G_check_fp_type(char *name, char *mapset);
struct Quant_table *G_quant_get_rule_for_d_raster_val(struct Quant *quant,
    DCELL value);
void G_init_null_patterns(void);
void G_internal_set_null_value(void *raster, int count, int null_is_zero,
    RASTER_MAP_TYPE data_type);

#ifdef __cplusplus
}
#endif

#endif
