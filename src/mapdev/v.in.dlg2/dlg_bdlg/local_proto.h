#pragma once

#include <cstdio>

int a_b_dlg(FILE *dlg, FILE *bin);
int b_d_dlg(FILE *bin, FILE *dlg);
int b_d_head(FILE *bin, FILE *dlg);
int read_dlg_head(FILE *dlg);
int write_bdlg_head(FILE *bin, int category);
void bound_box(double *coordinates, int vertex_count, double *north,
               double *south, double *east, double *west);
void pad(char *text, int width);
int read_doubles(FILE *file, int count, double *coordinates);
void write_int(FILE *file, int count, int *values);
int write_double(FILE *file, int count, double *coordinates);
void _put_dtype(char *buffer, double *value, int width, int decimals);
