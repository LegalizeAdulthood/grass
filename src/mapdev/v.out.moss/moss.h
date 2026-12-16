#ifdef GRASS_VECT_H
/* area_to_moss.c */
int area_to_moss(struct Map_info *map, struct Categories *categories, FILE *output,
                 int projection);
/* get_isle_xy.c */
int get_isle_xy(struct Map_info *map, int isle, int *count, double **x, double **y);
struct line_pnts *get__isle_xy(struct Map_info *map, int isle);
/* line_to_moss.c */
int line_to_moss(struct Map_info *map, struct Categories *categories, FILE *output,
                 int projection);
/* pnt_to_moss.c */
int point_to_moss(struct Map_info *map, struct Categories *categories, FILE *output,
                  int projection);
/* store_points.c */
int store_points(double *x, double *y, int count, struct line_pnts *points);
#endif

/* prune_points.c */
int prune_points(double x[], double y[], int *count, double tolerance);
/* site_to_moss.c */
int site_to_moss(FILE *sites, FILE *output, int projection);
/* wr_moss_coor.c */
int write_moss_coordinates(FILE *output, int count, double x[], double y[],
                           int island, int projection);
/* wr_moss_head.c */
int write_moss_header(FILE *output, int feature, int count, const char *attributes,
                      int projection);
