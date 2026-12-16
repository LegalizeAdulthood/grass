/* main.c */
int scan_cats(char *text, int *first, int *last);
int scan_names(struct Categories *labels, char *text, int *category);
/* xtract_area.c */
int xtract_area(int count, int categories[], char *input, char *output,
                int dissolve, int new_category);
int codes(int feature_type);
/* xtract_line.c */
int xtract_line(int count, int categories[], char *input, char *output,
                int new_category, int selected_type);
