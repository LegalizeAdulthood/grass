/* adjust.c */
int adjust_window(struct Cell_head *window);
/* zoom.c */
int zoom(struct Cell_head *window, char *name, char *mapset);
/* printwindow.c */
int print_window(struct Cell_head *window, int print_flag, int distance_flag);
