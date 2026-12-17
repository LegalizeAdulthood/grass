#include <stdio.h>
#include "gis.h"
#include "polish.h"

/* georesid.c - georeference residuals, with optional row and column effects. */
int georesid(double ***residuals, int rows, int columns, int depth,
             double *east, double *north, int effects, int count,
             double **row_effects, double **column_effects, double *overall)
{
    extern double *datax, *datay;
    extern int *cats;
    extern char **desc;

    const int maximum = count + (effects ? rows + columns + 1 : 0);
    if (maximum > LIMIT)
        G_fatal_error("Too many residual and effect points");
    for (int i = 0; i < count; ++i) {
        int node, row, column, level;
        if (sscanf(desc[i], "|%d|%d|%d|%d|", &node, &row, &column, &level) != 4 ||
            node < 0 || node >= rows * columns || row < 0 || row >= rows ||
            column < 0 || column >= columns || level < 0 || level >= depth)
            G_fatal_error("Invalid site association");
        datax[i] = east[node];
        datay[i] = north[node];
        snprintf(desc[i], MEDIAN_SITE_LABEL, "%g", residuals[row][column][level]);
        cats[i] = i + 1;
    }
    if (!effects)
        return count;

    const auto write_effect = [&](const double *coordinates, double value, const char *label) {
        if (value == EMPTY_CELL)
            return;
        datax[count] = coordinates[0];
        datay[count] = coordinates[1];
        snprintf(desc[count], MEDIAN_SITE_LABEL, "%g %s", value, label);
        cats[count] = count + 1;
        ++count;
    };
    for (int row = 0; row < rows; ++row)
        write_effect(row_effects[row], residuals[row][columns][0], "Row");
    for (int col = 0; col < columns; ++col)
        write_effect(column_effects[col], residuals[rows][col][0], "Column");
    write_effect(overall, residuals[rows][columns][0], "All");
    return count;
}
