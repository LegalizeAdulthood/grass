#pragma once

#include <vector>

#include "Vect.h"

/* interval.c */
int label_interval(struct Map_info *map, double interval);
/* label_lines.cpp */
void label_lines(const Map_info &map, int line, int category, std::vector<int> &categories);
/* line_center.cpp */
int get_line_center(double *x, double *y, const line_pnts *points);
