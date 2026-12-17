/* alloc_pats.c */
int allocate_pattern_array(void);
/* builtin.c */
int builtin_patterns(void);
/* case.c */
int lowercase(char *text);
int uppercase(char *text);
/* cat_color.c */
int cat_color_num(int category);
/* cellfile.c */
int cellfile(char *name, char *mapset);
/* chars.c */
/* chk_scale.c */
int check_scale(char *text);
/* color.c */
int set_colormode(char *name);
int build_color_tables(void);
int build_dither_tables(void);
int dump_color_tables(void);
int printer_color_number(int red, int green, int blue);
int red_carryover(int color);
int grn_carryover(int color);
int blu_carryover(int color);
int red_dither(unsigned char *value, int row, int column, int width);
int grn_dither(unsigned char *value, int row, int column, int width);
int blu_dither(unsigned char *value, int row, int column, int width);
/* comment.c */
int commentfile(char *text);
/* cont_move.c */
int move_abs(int x, int y);
int cont_abs(int x, int y);
/* diamond.c */
int diamond(int x, int y);
/* distance.c */
double distance(double east, double west);
/* do_grid.c */
int do_grid(void);
int do_grid_numbers(int panel);
/* do_labels.c */
int do_labels(int masked);
/* do_plfile.c */
int do_plfile(int masked);
/* do_sites.c */
int do_sites(void);
/* do_vectors.c */
int do_vectors(int masked);
/* dot.c */
int dot(int x, int y);
#ifdef GRASS_ICON_H
/* draw_icon.c */
int draw_icon(ICON *icon, int x, int y);
#endif
/* draw_line.c */
int draw_line(int x1, int y1, int x2, int y2);
/* draw_text.c */
int draw_text(char *text, int x, int y);
int text_line(int x1, int y1, int x2, int y2);
int set_text_background(int background);
int set_text_border(int border);
int set_text_color(int color);
int set_text_rotation(int rotation);
int set_text_size(double size);
int set_text_width(int width);
int set_text_xref(int xref);
int set_text_yref(int yref);
int set_text_scale(double scale);
int set_text_hwidth(int hwidth);
int set_text_hcolor(int hcolor);
int set_reasonable_text_size(void);
/* error.c */
int error(const char *key, const char *data, const char *message);
/* font.c */
int check_font(const char *name);
int select_font(const char *name);
int select_standard_font(void);
int list_fonts(void);
int get_font_char(int character, int *count, char **x, char **y);
/* getcats.c */
int getcats(void);
/* getgrid.c */
int getgrid(void);
/* graph_line.c */
int graph_line(int x1, int y1, int x2, int y2);
/* graph_pnt.c */
int graph_point(int x, int y);
/* graph_text.c */
int graph_char(int *x, int *y, double size, double rotation, int character);
int graph_text(int *x, int *y, double size, double rotation, char *text);
/* header.c */
int header(int panel, int panels, char *date);
/* input.c */
int input(int level, char *text, const char *const help[]);
int gobble_input(void);
/* input_pat.c */
int input_pattern(char *name);
/* key_data.c */
int key_data(char *text, char **key, char **data);
/* label.c */
int record_label(char *east, char *north, char *text);
/* lblfile.c */
int labelfile(char *name, char *mapset);
/* line_eq.c */
int line_eq(int x1, int y1, int x2, int y2, int x, int y);
/* line_style.c */
int set_line_style_solid(void);
int set_line_style(char *text, int colors[9]);
int regress_line_style(void);
#ifdef GRASS_GIS_H
/* ctable.c */
int ctable(struct Categories *categories, struct Colors *colors, struct Cell_stats *counts);
int do_label(FILE *, int);
/* lookup.c */
int lookup_from_pattern(CELL category, int row, int column);
/* map.c */
int map(struct Cell_head *window);
/* mask_vctrs.c */
int mask_vectors(CELL *cells);
/* parse_list.c */
int parse_val_list(char *text, DCELL **values);
/* scale.c */
int scale(struct Cell_head *window, int panel, int margin, char *text);
int unscaled(struct Cell_head *window, int rows, int columns);
int print_session(FILE *output);
int set_graphics(struct Cell_head *window, int width, int height);
/* trailer.c */
int trailer(struct Cell_head *window, int grid, char *scale_text);
#endif
/* main.c */
int usage(int);
/* outline.c */
int outlinefile(void);
/* parms.c */
/* patcc.c */
int main(int, char *[]);
/* patcolor.c */
int scan_patcolor(char *text, int *number, int *color);
/* pattern.c */
int add_pattern_to_list(char *name, long offset, int lines, int rows, int columns, int file);
int find_pattern(char *name, long *offset, int *lines, int *rows, int *columns, int *file);
int begin_pattern(char *name);
int store_pattern(char *text);
int end_pattern(void);
int any_patterns(void);
int open_pattern_file(int file, int mode);
int close_pattern_file(void);
int unlink_pattern_file(void);
/* plfile.c */
int record_point(double east, double north);
int record_line(double start_east, double start_north, double end_east, double end_north);
int add_to_plfile(char *text);
/* predef_pat.c */
int read_predefined_patterns(void);
/* scan_color.c */
int scan_color(char *text, int *number, int *red, int *green, int *blue);
/* scan_gis.c */
int scan_gis(const char *element, const char *description, const char *key, const char *data,
             char *name, char *mapset, int gobble);
/* scan_misc.c */
int scan_easting(char *text, double *east);
int scan_northing(char *text, double *north);
int scan_resolution(char *text, double *resolution);
/* scan_ref.c */
int scan_ref(char *text, int *x, int *y);
/* session.c */
int add_to_session(int indent, char *text);
int accept(void);
int reject(void);
/* set_color.c */
int set_color(int color);
/* set_grphcs.c */
int init_graphics(int columns);
/* set_pat.c */
int set_pattern(int category, char *name);
int set_all_patterns(void);
/* set_width.c */
int set_width(int width);
/* sitefile.c */
int sitefile(char *name, char *mapset);
/* sitesfile.c */
/* title.c */
int title(char *text);
/* vectdot.c */
int vect_type_is_dot(int type);
/* vectfile.c */
int vectfile(char *name, char *mapset);
/* vectr_info.c */
int vector_info(int index);
int vector_info_lines(int index);
/* windfile.c */
int windfile(char *name, char *mapset);
/* window_cnv.c */
int window_row(double);
int window_col(double);
/* window_lne.c */
int window_point(double, double);
int window_line(double, double, double, double);
/* yesno.c */
int yesno(char *key, char *text);
