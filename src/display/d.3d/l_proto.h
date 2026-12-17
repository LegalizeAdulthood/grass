/* check_opt.cpp */
int check_options(void);
/* clip.cpp */
int save_edges(int top, int bottom, int left, int right);
int draw_line(int do_null, int x1, int y1, int x2, int y2);
int draw_polygon(int *x, int *y, int count);
int draw_polyline(int *x, int *y, int count);
/* command.cpp */
int set_default_options(void);
/* cube.c */
int copy(int source[5], int destination[8], int i1, int i2, int i3, int i4);
int Reset_colors(float *red, float *green, float *blue, int colors);
int Reset_color(double red, double green, double blue, int color);
int _norm(double intensity);
/* draw_face.cpp */
int draw_north_face(DCELL min, DCELL max);
int draw_south_face(DCELL min, DCELL max);
int draw_east_face(DCELL min, DCELL max);
int draw_west_face(DCELL min, DCELL max);
/* get_inputs.cpp */
int get_inputs(int *action, char *erase_color);
int get_defaults(void);
int save_defaults(void);
/* get_range.cpp */
int get_range(DCELL *min, DCELL *max);
/* get_row.cpp */
int initialize_arrays(void);
int de_initialize_arrays(void);
int get_corners(int row, int **x1, int **y1, int **x2, int **y2);
int avg_rows(DCELL *average, DCELL *first, DCELL *second);
int no_avg_rows(DCELL *average, DCELL *row);
/* sigint.cpp */
int set_signals(void);
void sigint(int signum);
int check_signal(void);
/* threed.cpp */
int threed(int interactive);
int do_plot(int row_begin, int row_end, int row_direction, int column_begin,
            int column_end, int column_direction, int interactive, struct Colors *colors);
/* transform.cpp */
int establish_view(double from_x, double from_y, double from_z, double to_x, double to_y, double to_z, double view_angle);
int Screen_calc(DCELL cells[], double z_scale, int x[], int y[], double row, struct Cell_head *window, int do_zero);
int point_calc(double y, double z, double x, int *screen_x, int *screen_y);
