#pragma once

#include <cstdio>

inline double min_area, dot_ratio;
inline int area_cnt;

struct Map_info;
int do_dots(char *input, char *output, const char *counts,
            int use_names, int verbose);

#ifdef GRASS_VECTOR_DOT_TYPES
int put_dots(Map_info *map, int area, int count, FILE *output, int size_only);
int tmp_find_area(Map_info *map, P_AREA *area, double *size,
                  double *east, double *north, double *top, double *right,
                  double *left, double *bottom);
#endif
