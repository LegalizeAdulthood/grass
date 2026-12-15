#ifndef GRASS_DISPLAY_DRIVERLIB_H
#define GRASS_DISPLAY_DRIVERLIB_H

#ifdef __cplusplus
extern "C" {
#endif

/* dummies for the driver functions */
int Graph_Close(void);
int Graph_Set(int argc, char *argv[]);
/* Can_do.c */
int can_do_float(void);
/* Clr_table.c */
int reset_color(int index, int red, int green, int blue);
/* Draw_line.c */
int draw_line(int x1, int y1, int x2, int y2);
/* Get_w_box.c */
int Get_location_with_box(int cx, int cy, int *x, int *y, int *button);
/* Get_w_line.c */
int Get_location_with_line(int cx, int cy, int *x, int *y, int *button);
/* Get_w_pnt.c */
int Get_location_with_pointer(int *x, int *y, int *button);
/* Panel.c */
int Panel_save(char *name, int top, int bottom, int left, int right);
int Panel_restore(char *name);
int Panel_delete(char *name);
/* Plylne_abs.c */
int Polyline_abs(int *x, int *y, int count);
int Polyline_rel(int *x, int *y, int count);
/* Polygn_abs.c */
int Polygon_abs(int *x, int *y, int count);
int Polygon_rel(int *x, int *y, int count);
/* Raster.c */
int Raster_int(int num, int nrows, int *array, int withzeros, int color_type);
/* Returns.c */
int Screen_left(int *index);
int Screen_rite(int *index);
int Screen_bot(int *index);
int Screen_top(int *index);
int Get_num_colors(int *ncolors);
int color(int index);
/* Work.c */
int Has_work(void);
int Work_stream(void);
void Do_work(int opened);
/* Client.c */
void Client_Open(void);
void Client_Close(void);

/* lib functions */
int Box_abs(int x1, int y1, int x2, int y2);
int Box_rel(int x, int y);
int Color_table_float(void);
int Color_table_fixed(void);
int _get_lookup_for_color(int red, int grn, int blu);
int get_table_type(void);
int Color(int index);
int RGB_color(unsigned char r, unsigned char g, unsigned char b);
int Standard_color(int number);
int Color_offset(int n);
int get_color_offset(void);
int Cont_abs(int x, int y);
int Cont_rel(int x, int y);
int Erase(void);
int Font_get(char *filename);
int Get_text_box(char *text, int *t, int *b, int *l, int *r);
int Linemod(void *type);
int Move_abs(int x, int y);
int Get_current_xy(int *x, int *y);
int Move_rel(int x, int y);
int Number_of_colors(int *n);
int Polydots_abs(int *xarray, int *yarray, int number);
int Polydots_rel(int *xarray, int *yarray, int number);
int Set_RGB_color(unsigned char r[256], unsigned char g[256], unsigned char b[256]);
int RGB_raster(int n, int nrows, unsigned char *r, unsigned char *g, unsigned char *b, unsigned char *nul);
int Raster_char(int num, int nrows, unsigned char *array, int withzeros, int color_type);
int Raster_int_def(int num, int nrows, int *array, int withzeros, int color_type);
int Reset_colors(int min, int max, unsigned char *red, unsigned char *grn, unsigned char *blu);
int Reset_color(unsigned char red, unsigned char green, unsigned char blue, int number);
int Set_window(int T, int B, int L, int R);
int window_clip(double *new_x, double *new_y, double *cur_x, double *cur_y);
int Text(char *text);
int Text_size(int x, int y);
int Text_rotation(double val);
int clip(double s, double n, double w, double e, double *x, double *y, double *c_x, double *c_y);
int assign_fixed_color(int user_color, int real_color);
int get_fixed_color(int user_color);
int get_fixed_color_array(int *a, int num);
int assign_standard_color(int user_color, int real_color);
int get_standard_color(int user_color);
int get_max_std_colors(void);
int init_font(char *filename);
int get_char_vects(unsigned char achar, int *n, unsigned char **X, unsigned char **Y);
int drawchar(double text_size_x, double text_size_y, double sinrot, double cosrot, unsigned char character);
int soft_text_ext(int x, int y, double text_size_x, double text_size_y, double text_rotation, char *string);
int get_text_ext(int *top, int *bot, int *left, int *rite);
int soft_text(int x, int y, double text_size_x, double text_size_y, double text_rotation, char *string);
int onechar(int x, int y, double text_size_x, double text_size_y, double text_rotation, unsigned char achar);
int _get_color_index(int number);
int _get_color_index_array(int *a, int num);

/* connect_{sock,fifo}.c */
#ifdef USE_G_SOCKS
int get_connection_sock(int listenfd, int *rfd, int *wfd, int other_fd);
int prepare_connection_sock(char *me, char *sockpath);
#else
int get_connection_fifo(char *files, int *rfd, int *wfd, int nonblock);
#endif /* USE_G_SOCKS */
int check_connection(char *me, char *link);

/* command.c */
void command_init(int rfd, int wfd);
int command_get_input(void);
int process_command(int c);
void Respond(void);
int get_command(char *command);


#ifdef __cplusplus
}
#endif

#endif
