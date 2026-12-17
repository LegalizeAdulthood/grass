#pragma once

struct octtree;
struct quadruple;

int translate_oct(struct octtree *tree, double numberx, double numbery,
                  double numberz, double numberw);
int interp_call(struct octtree *root, struct octtree *tree);
int min1(int arg1, int arg2);
int max1(int arg1, int arg2);
double amax1(double arg1, double arg2);
double amin1(double arg1, double arg2);
double erfr(double rf2);
double crs(double x);
double crsd(double x, double fi);
double crsdr2(double x, double fi);
double crsdd(double x, double fi);
int LINEQS(int DIM1, int N1, int N2, int *error, double *determinant);
void clean_fatal_error(const char *str);
int COGRR1(double x_or, double y_or, double z_or, int n_rows, int n_cols,
           int n_levs, int n_points, struct quadruple *points);
int POINT(int n_points, struct quadruple *points);
int INPUT(int field);
int OUTGR();
