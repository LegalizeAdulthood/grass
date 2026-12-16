/*-
 * Written by H. Mitasova, I. Kosinovsky, D. Gerdes Fall 1992
 * University of Illinois
 * US Army Construction Engineering Research Lab
 * Copyright 1992, H. Mitasova (University of Illinois),
 * I. Kosinovsky, (USA-CERL), and D.Gerdes (USA-CERL)
 *
 * Modified by H.Mitasova November 1996 to include variable smoothing
 */


#ifndef DATAQUAD_H

#define DATAQUAD_H

#define NW   1
#define NE   2
#define SW   3
#define SE   4

struct triple   {
  double x;
  double y;
  double z;
  double sm;         /* structure extended to incl. variable smoothing */
};

struct quaddata {
  double x_orig;
  double y_orig;
  double xmax;
  double ymax;
  int    n_rows;
  int    n_cols;
  int    n_points;
  struct triple  *points;
};

struct triple * quad_point_new(double x, double y, double z, double sm);
struct quaddata * quad_data_new(double x_or, double y_or, double xmax,
    double ymax, int rows, int cols, int n_points, int kmax);
int quad_compare(struct triple *point, struct quaddata *data);
int quad_add_data(struct triple *point, struct quaddata *data, double dmin);
int quad_intersect(struct quaddata *data_inter, struct quaddata *data);
int quad_division_check(struct quaddata *data, int kmax);
struct quaddata ** quad_divide_data(struct quaddata *data, int kmax,
    double dmin);
int quad_get_points(struct quaddata *data_inter, struct quaddata *data,
    int MAX);

#endif
