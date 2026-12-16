/* add_arc.c */
int dxf_add_arc(FILE *dxf_file);
/* add_bounds.c */
int dxf_add_boundaries(void);
/* add_circle.c */
int dxf_add_circle(FILE *dxf_file);
int make_arc(int offset, double centerx, double centery, double radius,
             double start_angle, double finish_angle, int flag);
/* add_extents.c */
int dxf_add_extents(void);
/* add_line.c */
int dxf_add_line(FILE *dxf_file);
/* add_point.c */
int dxf_add_point(FILE *dxf_file);
/* add_polyline.c */
int dxf_add_polyline(FILE *dxf_file);
int write_polylines(DXF_DIG *layer, int count);
/* check_ext.c */
int dxf_check_ext(double x, double y);
/* close_layer.c */
int dxf_close_layer(int open_count);
/* debug.c */
int debuginit(void);
int debugf(const char *format, ...);
/* entities.c */
int dxf_entities(FILE *dxf_file);
/* find_lines.c */
int dxf_find_lines(FILE *dxf_file);
/* header.c */
int dxf_header(FILE *dxf_file);
/* init_chars.c */
int dxf_init_chars(void);
/* label_box.c */
int dxf_add_labelbox(FILE *dxf_file);
int dxf_readcode(FILE *dxf_file);
/* main.c */
int add_line_layer(char *name);
int add_att_layer(char *name);
int add_layer(char *name, char *list[][2], int *count);
int _add_layer(char *list[][2], int *count, char *original, char *alias);
char *remap(char *name, int type);
char *dxf_fgets(char *buffer, int size, FILE *input);
int extra_help(void);
int big_percent(unsigned long progress, unsigned long total, int step);
/* make_header.c */
int dxf_make_header(DXF_DIG *layer);
/* open_layer.c */
int dxf_open_layer(int type, int count);
FILE *dxf_open_binary_layer(char *filename, const char *mode);
/* reopen_layer.c */
int dxf_reopen_layer(int type, int closed_count, int open_count);
/* which_layer.c */
DXF_DIG *dxf_which_layer(char *name, int type);
int set_status(int count);
int find_highest_status(void);
