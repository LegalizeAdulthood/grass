#define SITE_ATTR_CAT 1
#define SITE_ATTR_STR 2
#define SITE_ATTR_DBL 3
#define SITE_ATTR_COORD 4
#define SITE_ATTR_DIM 5

/* do_labels.c */
int initialize_options(void);
int do_labels(FILE *input, struct Cell_head window, char *position,
              char *text_color, char *text_size, char *background_color,
              char *border_color, char *font, int column, int index, int mouse,
              int mark, const char *sites_path);
int show_it(int);
int scan_ref(char *);
char* G_strchg(char*, char, char);
