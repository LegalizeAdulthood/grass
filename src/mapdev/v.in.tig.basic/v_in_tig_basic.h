/* v.in.tig.bas.c */
int cmp_type2(const void *left, const void *right);
int usage(char *program);
double mscale(double value);
std::string make_sort_name(const char *source);
int set_max_min(double *x, double *y, int count, double *west, double *south,
                double *east, double *north);
int make_utms(double *x, double *y, int *zone, int count);
int r_shape_file(struct r2 *shape, double *x, double *y, FILE *input);
int ll_from_str(char *text, double *longitude, double *latitude);
int my_atoi(char *text, int width);
int get_tiger_record(FILE *input, int type, char *buffer);
int type2_number(FILE *input);
int check_wanted(int record, FILE *list);
