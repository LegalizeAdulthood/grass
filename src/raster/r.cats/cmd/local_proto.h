/* cats.c */
int get_cats(char *name, char *mapset);
int next_cat(long *category);
/* main.c */
int print_label(long category);
int print_d_label(double value);
int scan_cats(char *text, long *first, long *last);
int scan_vals(char *text, double *value);
