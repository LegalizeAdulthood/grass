/* Pmap.c */
int Pmap(char *scriptfile, int background);
/* ask_bg.c */
int ask_background(FILE *output);
/* ask_cell.c */
int ask_cell(FILE *output);
/* ask_color.c */
int ask_color(char *description, FILE *output);
/* ask_grid.c */
int ask_grid(FILE *output);
/* ask_icon.c */
int ask_for_icon(char *description, FILE *output);
float ask_icon_size(void);
/* ask_labels.c */
int ask_labels(FILE *output);
/* ask_legend.c */
int ask_legend(FILE *output, int has_raster);
/* ask_masked.c */
int ask_masked(char *description, FILE *output);
/* ask_scale.c */
int ask_scale(FILE *output);
/* ask_sites.c */
int ask_sites(FILE *output);
/* ask_vect.c */
int ask_vectors(FILE *output);
/* ask_width.c */
int ask_width(char *description, FILE *output);
/* hitreturn.c */
int hitreturn(void);
/* input.c */
int input(char *text, int capacity);
/* newscreen.c */
int newscreen(int clear);
/* record.c */
int begin_record(const char *name);
int add_record(const char *text);
int end_record(void);
int print_record(void);
/* scan_color.c */
int scan_color(char *text, int error_level);
/* scan_scale.c */
int scan_scale(char *text);
/* yes.c */
int yes(const char *prompt);
