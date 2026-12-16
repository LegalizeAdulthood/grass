#pragma once

#include <vector>

#include "Vect.h"

/* interval.c */
int label_interval(struct Map_info *map, double interval);
/* label_lines.cpp */
void label_lines(const Map_info &map, int line, int category, std::vector<int> &categories);
/* line_center.cpp */
int get_line_center(double *x, double *y, const line_pnts *points);

struct LabelEndpoints
{
    int first;
    int second;
};

/* corridor.cpp */
LabelEndpoints contour_endpoints(const Map_info &contours, const P_LINE &outline,
                                 const line_pnts &points, const std::vector<int> &categories,
                                 int category);
