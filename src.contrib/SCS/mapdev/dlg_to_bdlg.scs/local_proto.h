#pragma once

#include <cstdio>

int a_b_dlg(FILE *dlg, FILE *bin, FILE *categories);
int read_dlg_head(FILE *dlg);
int write_bdlg_head(FILE *binary, int category);
int read_int(FILE *file, int count, int *values);
int read_doubles(FILE *file, int count, double *coordinates);
void pad(char *text, int width);
void bound_box(double *coordinates, int count, double *north, double *south,
               double *east, double *west);
