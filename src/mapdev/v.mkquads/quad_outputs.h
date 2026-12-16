#pragma once

#include "quad_structs.h"

void create_quad_vector(char *name, const Cell_head &window, const QuadGrid &grid,
                        QuadProjection &projection);

void create_quad_point_files(char *name, const QuadGrid &grid, QuadProjection &projection,
                             bool sites, bool registration);
void create_quad_windows(const Cell_head &window, const QuadGrid &grid,
                         QuadProjection &projection);
void print_quad_report(FILE *output, const QuadGrid &grid, QuadProjection &projection,
                       bool encompass);
