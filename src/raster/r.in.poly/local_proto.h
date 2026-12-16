/* get_item.cpp */
int get_item(FILE *fd, int *type, long *category, double **east, double **north,
             int *count, struct Categories *labels);
/* getformat.cpp */
int getformat(FILE *fd);
/* poly2rast.cpp */
int poly_to_rast(char *input_file, char *raster_map, char *title, int nrows);
/* raster.cpp */
int begin_rasterization(int nrows, int format);
int configure_plot(void);
int output_raster(int fd);
int set_cat(long category);
int raster_dot(int x, int y);
