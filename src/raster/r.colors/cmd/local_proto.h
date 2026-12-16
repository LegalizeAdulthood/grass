/* eq.c */
int eq_grey_colors(char *name, char *mapset, struct Colors *colors, int quiet);
/* log.c */
int log_grey_colors(char *name, char *mapset, struct Colors *colors,
                    int quiet, int min, int max);
int G_make_histogram_log_colors(struct Colors *colors, struct Cell_stats *stats,
                                int min, int max);
/* main.c */
int main(int argc, char *argv[]);
int more_usage(void);
/* rules.c */
int read_color_rules(FILE *stream, struct Colors *colors, int quiet,
                     DCELL min, DCELL max, int is_fp);
