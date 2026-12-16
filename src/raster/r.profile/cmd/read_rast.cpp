/*
 * $Id$
 *
 * Copyright (C) 2000 by the GRASS Development Team
 * Author: Bob Covill <bcovill@tekmap.ns.ca>
 *
 * This Program is free software under the GPL (>=v2)
 * Read the file COPYING coming with GRASS for details
 *
 *
 */

#include <cmath>
#include "gis.h"
#include "local_proto.h"

int read_rast(double east, double north, double distance, int fd, int coords,
              RASTER_MAP_TYPE type, FILE *output, char *null_value)
{
    Cell_head window;
    G_get_window(&window);
    const double row = G_northing_to_row(north, &window);
    const double col = G_easting_to_col(east, &window);
    char value[128];
    const char *sample = null_value;
    if (row >= 0 && row < window.rows && col >= 0 && col < window.cols) {
        DCELL *cells = G_allocate_d_raster_buf();
        if (G_get_d_raster_row(fd, cells, static_cast<int>(row)) < 0)
            G_fatal_error("Unable to read profile raster row");
        DCELL cell = cells[static_cast<int>(col)];
        G_free(cells);
        if (!G_is_d_null_value(&cell)) {
            if (type == CELL_TYPE)
                snprintf(value, sizeof(value), "%d", static_cast<CELL>(cell));
            else
                snprintf(value, sizeof(value), "%f", cell);
            sample = value;
        }
    }

    if (coords)
        fprintf(output, "%f %f %f %s\n", east, north, distance, sample);
    else
        fprintf(output, "%f %s\n", distance, sample);
    return 0;
}
