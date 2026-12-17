#include <cstdlib>
#include <cmath>
#include <limits>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "gis.h"
#include "local_proto.h"

/********************************************************************/
/*                                                                  */
/* getraster - import grid component of e00 - M. Wurtz (1998-10-10) */
/*                                                                  */
/********************************************************************/

extern int debug;		/* debug level (verbosity) */
extern double scale;		/* scale of coordinates (Cf PRJ) */
extern FILE *fdlog;		/* log file descriptor */

void getraster( char *name, int flag, int prec)
{
    int rows, cols, depth;
    double xres, yres, xmin, ymin, xmax, ymax, missing;
    char line[84];

    /* E00 represents null values using a sentinel declared in the grid header. */
    read_e00_line(line);
    if (sscanf(line, "%d%d%d%lf", &cols, &rows, &depth, &missing) != 4 ||
        cols <= 0 || rows <= 0)
        G_fatal_error("Invalid E00 grid dimensions");
    read_e00_line(line);
    if (sscanf(line, "%lf%lf", &xres, &yres) != 2 || xres <= 0 || yres <= 0)
        G_fatal_error("Invalid E00 grid resolution");
    read_e00_line(line);
    if (sscanf(line, "%lf%lf", &xmin, &ymin) != 2)
        G_fatal_error("Invalid E00 grid southwest corner");
    read_e00_line(line);
    if (sscanf(line, "%lf%lf", &xmax, &ymax) != 2)
        G_fatal_error("Invalid E00 grid northeast corner");

    if (debug > 3)
    {
        fprintf(fdlog, "%d cols, %d rows, depth = %d\n", cols, rows, depth);
        fprintf(fdlog, "xres = %f, yres = %f\n", xres, yres);
        fprintf(fdlog, "xmin = %f, ymin = %f\n", xmin, ymin);
        fprintf(fdlog, "xmax = %f, ymax = %f\n", xmax, ymax);
    }
    if (!flag)
    {
        ignore("EOG", 0);
        return;
    }
    if (depth != 1 && depth != 2)
        G_fatal_error("Unknown E00 grid format %d", depth);

    /* Use the existing location and the grid's post-projection bounds. */
    struct Cell_head region;
    G_get_set_window(&region);
    region.rows = rows;
    region.cols = cols;
    region.west = xmin * scale;
    region.south = ymin * scale;
    region.east = xmax * scale;
    region.north = ymax * scale;
    G_adjust_Cell_head(&region, 1, 1);
    region.format = 4;      /* Should be derived from the INFO .STA record. */
    region.compressed = 0;  /* The interchange grid itself is not compressed. */
    if (flag > 1)
        G_put_window(&region);
    G_set_window(&region);

    RASTER_MAP_TYPE type = CELL_TYPE;
    if (depth == 2)
    {
        type = prec ? DCELL_TYPE : FCELL_TYPE;
        G_set_fp_type(type);
    }
    const int raster = type == CELL_TYPE ? G_open_cell_new(name) : G_open_fp_cell_new(name);
    if (raster < 0)
        G_fatal_error("Cannot create E00 raster %s", name);
    void *values = G_allocate_raster_buf(type);
    const int cells_per_line = type == DCELL_TYPE ? 3 : 5;
    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < cols; )
        {
            read_e00_line(line);
            char *token = line;
            for (int cell = 0; cell < cells_per_line && column < cols; cell++, column++)
            {
                char *end = nullptr;
                const double value = std::strtod(token, &end);
                if (end == token)
                    G_fatal_error("Missing E00 elevation at row %d column %d", row + 1, column + 1);
                void *slot = G_incr_void_ptr(values, column * G_raster_size(type));
                if (value == missing || (type == FCELL_TYPE &&
                                         static_cast<FCELL>(value) == static_cast<FCELL>(missing)))
                    G_set_null_value(slot, 1, type);
                else
                {
                    if (type == CELL_TYPE && (!std::isfinite(value) ||
                        value < std::numeric_limits<CELL>::min() || value > std::numeric_limits<CELL>::max()))
                        G_fatal_error("E00 cell value is outside the integer raster range");
                    G_set_raster_value_d(slot, value, type);
                }
                token = end;
            }
        }
        if (G_put_raster_row(raster, values, type) < 0)
            G_fatal_error("Cannot write E00 raster row");
        G_percent(row, rows, 10);
    }
    G_percent(rows, rows, 10);
    G_close_cell(raster);
    G_free(values);
    ignore("EOG", 0);
}
