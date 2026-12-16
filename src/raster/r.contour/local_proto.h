/* cont.cpp */
void contour(double *levels, int count, Map_info &map, DCELL **values,
             Cell_head window, FILE *attributes, int quiet, int no_error,
             int minimum_points);
int checkedge(DCELL first, DCELL second, double level);
/* line_cent.cpp */
int get_line_center(double *east, double *north, struct line_pnts *points);
/* main.cpp */
DCELL **get_z_array(int fd, int rows, int cols, int quiet);
double *getlevels(Option *levels, Option *max, Option *min, Option *step,
                  FPRange *range, int *count, int quiet);
void displaceMatrix(DCELL **values, int rows, int cols, double *levels,
                    int count, int quiet);
void writeCategorySupport(double *levels, int count, char *output, char *input);
