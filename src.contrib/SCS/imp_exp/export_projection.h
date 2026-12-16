#pragma once

struct Key_Value;

struct ScsCoordinate {
    double x;
    double y;
};

/* Convert projected coordinates into longitude and latitude in degrees. */
void scs_project_corners(struct Key_Value *projection, ScsCoordinate (&corners)[4]);
