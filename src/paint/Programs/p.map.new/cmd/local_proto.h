/* barscale.c */
int record_barscale(char *, char *);
/* case.c */
int lowercase(char *text);
int uppercase(char *text);
/* cat_color.c */
int cat_color_num(register int);
/* cellfile.c */
int cellfile(char *name, char *mapset);
/* chk_scale.c */
int check_scale(char *text);
/* color.c */
int set_colormode(char *name);
int build_color_tables(void);
int build_dither_tables(void);
int dump_color_tables(void);
int printer_color_number(int red, int green, int blue);
int red_carryover(register int);
int grn_carryover(register int);
int blu_carryover(register int);
int red_dither(unsigned char *value, int row, int column, int width);
int grn_dither(unsigned char *value, int row, int column, int width);
int blu_dither(unsigned char *value, int row, int column, int width);
/* colrtable.c */
int record_ctable(void);
/* comment.c */
int commentfile(char *text);
/* cont_move.c */
int move_abs(int x, int y);
int cont_abs(int x, int y);
/* diamond.c */
int diamond(int x, int y);
/* distance.c */
double distance(double east, double west);
/* do_barscale.c */
int do_barscales(void);
/* do_grid.c */
int do_grid(void);
int do_grid_numbers(int panel);
/* do_labels.c */
int do_labels(int masked);
/* do_legend.c */
int do_legends(void);
/* do_legendfin.c */
int do_legends(void);
/* do_newgrid.c */
int do_newgrid(void);
/* do_plfile.c */
int do_plfile(int masked);
/* do_region.c */
int do_region(int);
/* do_rscale.c */
int do_rscale(void);
/* do_sites.c */
int do_sites(void);
/* do_vectors.c */
int do_vectors(int masked);
/* error.c */
int error(const char *key, const char *data, const char *message);
/* getcats.c */
int getcats(void);
/* getd.c */
int getd(char *, char **, char **);
/* getdata.c */
int getdata(char *, char **, char **);
/* getgrid.c */
int getgrid(void);
/* getnline.c */
int getdata(char *, char **, char **);
/* getpat.c */
int getpat(char *, char **, char **);
/* getrast.c */
int getrast(void);
/* getsite.c */
int getsite(void);
/* getvect.c */
int getvect(void);
/* header.c */
int header(int panel, int panels, char *date);
/* input.c */
int input(int level, char *text, const char *const help[]);
int gobble_input(void);
/* key_data.c */
int key_data(char *text, char **key, char **data);
/* label.c */
int record_label(char *east, char *north, char *text);
/* lblfile.c */
int labelfile(char *name, char *mapset);
/* legendtable.c */
int record_legendtable(char *, char *);
/* line_eq.c */
int line_eq(int x1, int y1, int x2, int y2, int x, int y);
/* line_style.c */
int set_line_style_solid(void);
int set_line_style(char *text, int colors[9]);
int regress_line_style(void);
/* linefile.c */
int linefile(double, double, double, double);
/* main.c */
int usage(int);
/* mask_grid.c */
int pre_mask_grid(void);
int mask_grid(void);
/* outline.c */
int outlinefile(void);
/* plfile.c */
int record_point(double east, double north);
int record_line(double start_east, double start_north, double end_east, double end_north);
int add_to_plfile(char *text);
/* redraw_bar.c */
int redraw_barscale(double, double, int, double, int, int);
/* regionfile.c */
int regionfile(char *, char *);
/* rotatebox.c */
void getbox(double, int, int);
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
/* set_diffus.c */
int set_diffusion_color(int);
/* set_grphcs.c */
int init_graphics(int columns);
/* set_width.c */
int set_width(int width);
/* sitefile.c */
int sitefile(char *name, char *mapset);
/* title.c */
int title(char *text);
/* vdrawb.c */
int dvect(int, int);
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

#ifdef GRASS_VECT_H
/* vectdraw.c */
int vectdraw(struct Map_info *);
#endif

#ifdef GRASS_GIS_H
int print_session(FILE *output);
/* do_labels.c */
int do_label(FILE *, int);
/* do_barscale.c */
int do_barscale(FILE *);
/* ctable.c */
int ctable(struct Categories *categories, struct Colors *colors, struct Cell_stats *counts);
/* do_cat.c */
int do_cats(struct Colors *);
int do_cat(FILE *, struct Colors *);
/* do_ramp.c */
int do_ramps(struct Cell_stats *);
int do_ramp(FILE *, struct Cell_stats);
/* get_cat.c */
int get_cat(struct Cell_stats *);
/* get_catcolor.c */
int get_catcolr(DCELL,int,int);
/* lookup.c */
int lookup_from_pattern(CELL category, int row, int column);
/* map10.c */
int map(struct Cell_head *window);
/* mask_vctrs.c */
int mask_vectors(CELL *cells);
/* parse_list.c */
int parse_val_list (char *, DCELL **);
/* pre_legend.c */
int pre_legend(struct Cell_stats *);
/* scale.c */
int scale(struct Cell_head *window, int panel, int margin, char *text);
int unscaled(struct Cell_head *window, int rows, int columns);
/* set_grphcs.c */
int set_graphics(struct Cell_head *window, int width, int height);
/* trailer.c */
int trailer(struct Cell_head *window, int grid, char *scale_text);
#endif
