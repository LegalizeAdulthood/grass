#pragma once

#include "gis.h"

enum class GridAttributes { none, constant, rows, columns };

struct GridDescription
{
    int rows;
    int columns;
    double length;    /* Distance to shift one cell to the east. */
    double width;     /* Distance to shift one cell to the north. */
    double origin_x;  /* Lower left point of the grid. */
    double origin_y;
    double angle;
};

struct GridPoint
{
    double x;
    double y;
};

class GridTransform
{
public:
    explicit GridTransform(const GridDescription &description);
    GridPoint point(double column, double row) const;

private:
    const GridDescription &grid;
    double cosine;
    double sine;
};

void create_vector_grid(char *name, const GridDescription &grid, const Cell_head &window,
                        GridAttributes attributes, CELL value, bool quiet);
void write_grid_attributes(char *name, const GridDescription &grid, const GridTransform &transform,
                           GridAttributes attributes, CELL value);
