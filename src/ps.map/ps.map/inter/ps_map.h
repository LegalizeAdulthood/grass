/* PSmap.c */
int PSmap(const char *scriptfile, const char *output, int background);
/* ask_bg.c */
int ask_background(FILE *);
/* ask_cell.c */
int ask_cell(FILE *);
/* ask_color.c */
int ask_color(const char *name, FILE *output);
/* ask_grid.c */
int ask_grid(FILE *);
/* ask_header.c */
int ask_header(FILE *);
/* ask_icon.c */
int ask_for_icon(char *, FILE *);
float ask_icon_size(void);
/* ask_labels.c */
int ask_labels(FILE *);
/* ask_legend.c */
int ask_legend(FILE *, int);
/* ask_masked.c */
int ask_masked(const char *name, FILE *output);
/* ask_scale.c */
int ask_scale(FILE *);
/* ask_sites.c */
int ask_sites(FILE *);
/* ask_vect.c */
int ask_vectors(FILE *);
/* ask_width.c */
int ask_width(const char *name, FILE *output);
/* hitreturn.c */
int hitreturn(void);
/* input.c */
int input(char *);
/* main.c */
int main(int, char *[]);
/* newscreen.c */
int newscreen(int);
const char *PSpainter_name(void);
/* record.c */
int begin_record(const char *label);
int add_record(const char *name);
int end_record(void);
int print_record(void);
/* scan_color.c */
int scan_color(char *color);
int scan_acolor(char *color);
int ask_acolor(const char *name, FILE *output);
/* scan_scale.c */
int scan_scale(char *);
/* yes.c */
int yes(const char *question);
