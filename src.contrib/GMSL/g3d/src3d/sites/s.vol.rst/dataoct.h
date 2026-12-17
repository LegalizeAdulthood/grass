#pragma once

#define NWT  1
#define NET  2
#define SWT  3
#define SET  4
#define NWB  5
#define NEB  6
#define SWB  7
#define SEB  8

#define NUMLEAFS 8

struct quadruple   {
  double x;
  double y;
  double z;
  double w;
};

struct octdata {
  double x_orig;
  double y_orig;
  double z_orig;
  int    n_rows;
  int    n_cols;
  int    n_levs;
  int    n_points;
  struct quadruple  *points;
 };

struct quadruple *point_new(double x, double y, double z, double w);
struct octdata *data_new(double x_orig, double y_orig, double z_orig,
                         int n_rows, int n_cols, int n_levs, int n_points);
int oct_compare(struct quadruple *point, struct octdata *data);
int oct_add_data(struct quadruple *point, struct octdata *data);
int oct_division_check(struct octdata *data);
struct octdata **oct_divide_data(struct octdata *data);
int oct_intersect(double xmin, double xmax, double ymin, double ymax,
                  double zmin, double zmax, struct octdata *data);
int oct_get_points(struct quadruple *points, struct octdata *data,
                   double xmin, double xmax, double ymin, double ymax,
                   double zmin, double zmax, int MAX);
