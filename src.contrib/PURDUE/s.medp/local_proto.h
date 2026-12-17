#pragma once

#include <cstdio>

/* cats_att.c */
void write_cats_att(FILE *attributes, FILE *categories, int count, int verbose);
/* georesid.c */
int georesid(double ***residuals, int rows, int columns, int depth,
             double *east, double *north, int effects, int count,
             double **row_effects, double **column_effects, double *overall);
/* iteration.c */
int iteration(int count);
/* length.c */
double length(int x1, int y1, int x2, int y2);
/* medpolish.c */
int median_polish(double ***values, double ***previous, int *iterations,
                  int rows, int columns, int depth, double threshold, int verbose);
int dblcompare(const void *first, const void *second);
int converged(double ***values, double ***previous, int rows, int columns,
              int depth, double threshold);
/* myprint.c */
int myprint(double ***values, double ***previous);
/* readsites.c */
int readsites(FILE *input, int all, int verbose);
/* report.c */
int print_report(double ***original, double ***residuals, FILE *output,
                 int rows, int columns, int depth, int verbose);

#ifdef GRASS_VECT_H
/* examine.c */
int examine_grid(struct Map_info *map, int *rows, int *columns, double *east,
                 double *north, int verbose, double **row_effects,
                 double **column_effects, double *overall);
/* handle.c */
int handle(struct Map_info *map, int count, int verbose, double threshold,
           int effects, int report, FILE *output);
/* longest.c */
double longestline(struct Map_info *map);
/* points.c */
void write_points(struct Map_info *map, int count, int verbose);
#ifdef GRASS_GIS_H
/* init_head.c */
int init_header(FILE *vector, struct Cell_head *region, struct dig_head *header);
#endif
#endif

#ifdef GRASS_GIS_H
/* wind_overlap.c */
int G_window_overlap(struct Cell_head *window, double north, double south,
                     double east, double west);
double G_window_percentage_overlap(struct Cell_head *window, double north,
                                   double south, double east, double west);
#endif
