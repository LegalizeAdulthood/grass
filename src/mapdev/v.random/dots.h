#pragma once

#include "Vect.h"

struct DotAreaResult
{
    double square_meters;
    int points_written;
};

/* Initialize polygon area calculations before processing vector areas. */
DotAreaResult plot_area_dots(Map_info &map, int area, int requested, FILE *output);
