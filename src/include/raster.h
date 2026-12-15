#ifndef _GRASS_RASTER_H
#define _GRASS_RASTER_H
#include "monitors.h"

#ifdef __cplusplus
extern "C" {
#endif
int R_box_abs(int x1, int y1, int x2, int y2);
int R_box_rel(int x, int y);
int R_color_table_float(void);
int R_color_table_fixed(void);
int R_color_offset(int n);
int R_color(int index);
int R_standard_color(int index);
int R_cont_abs(int x, int y);
int R_cont_rel(int x, int y);
int R_erase(void);
int R_flush(void);
int R_font(char *name);
int R_get_color_index(float red, float green, float blue);
int R_get_num_colors(int *n);
int R_get_text_box(char *sometext, int *t, int *b, int *l, int *r);
int R_get_location_with_box(int cx, int cy, int *wx, int *wy, int *button);
int R_get_location_with_line(int cx, int cy, int *wx, int *wy, int *button);
int R_get_location_with_pointer(int *wx, int *wy, int *button);
int R_move_abs(int x, int y);
int R_move_rel(int x, int y);
int R_panel_save(char *name, int t, int b, int l, int r);
int R_panel_restore(char *name);
int R_panel_delete(char *name);
struct MON_CAP *R_parse_monitorcap(int field, char *key);
int R_polydots_abs(int *xarray, int *yarray, int number);
int R_polydots_rel(int *xarray, int *yarray, int number);
int R_polyline_abs(int *xarray, int *yarray, int number);
int R_polyline_rel(int *xarray, int *yarray, int number);
int R_polygon_abs(int *xarray, int *yarray, int number);
int R_polygon_rel(int *xarray, int *yarray, int number);
int R_RGB_color(unsigned char red, unsigned char grn, unsigned char blu);
int R_set_RGB_color(unsigned char *r, unsigned char *g, unsigned char *b);
int R_RGB_raster(int n, int nrows, unsigned char *red, unsigned char *grn,
                 unsigned char *blu, unsigned char *nul);
int R_raster(int num, int nrows, int withzero, int *ras);
int R_raster_char(int num, int nrows, int withzero, unsigned char *ras);
int R_raster_int(int num, int nrows, int withzero, int *ras);
int R_reset_color(unsigned char red, unsigned char grn, unsigned char blu, int number);
int R_reset_colors(int min, int max, unsigned char *red, unsigned char *grn,
                   unsigned char *blu);
int R_screen_left(void);
int R_screen_rite(void);
int R_screen_bot(void);
int R_screen_top(void);
int R_set_window(int t, int b, int l, int r);
int R_text(char *sometext);
int R_text_rotation(float rotation);
int R_text_size(int width, int height);
int _send_ident(int command);
int _send_char(const unsigned char *value);
int _send_char_array(int count, const unsigned char *values);
int _send_int_array(int count, int *values);
int _send_float_array(int count, float *values);
int _send_int(int *value);
int _send_float(float *value);
int _send_text(const char *text);
int _get_char(char *value);
int _get_int(int *value);
int _get_float(float *value);
int _get_text(char *text);
char *_get_text_2(void);
int _get(char *buffer, int count);
int flushout(void);
int R_open_driver(void);
int R_open_quiet(void);
int _hold_signals(int hold);
int R_kill_driver(void);
int R_close_driver(void);
int R_release_driver(void);
int R_stabilize(void);
int R_pad_append_item(const char *item, const char *value, int replace);
int R_pad_delete_item(const char *name);
int R_pad_get_item(const char *item, char ***list, int *count);
int R_pad_list_items(char ***list, int *count);
int R_pad_set_item(const char *item, const char *value);
int _get_list(char ***list, int *count);
int R_pad_freelist(char **list, int count);
int R_pad_create(char *pad);
int R_pad_current(char *name);
int R_pad_delete(void);
int R_pad_invent(char *pad);
int R_pad_list(char ***list, int *count);
int R_pad_select(const char *pad);
int R_pad_perror(const char *msg, int code);

/* freetype */
int R_font_freetype(char *name);
int R_font_freetype_release(void);
int R_charset(char *name);

#ifdef __cplusplus
}
#endif

#endif
