/*
 * Write quadrangle points to registration and sites files for digitizing.
 * Latitude is north-south and longitude is east-west.
 * Written by the GRASS Team, Fall of 88, -mh.
 */
#include <cmath>

#include "quad_outputs.h"

static bool close_points(FILE *output)
{
    if (!output)
        return true;
    const bool wrote = ferror(output) == 0;
    const int closed = fclose(output);
    return wrote && closed == 0;
}

void create_quad_point_files(char *name, const QuadGrid &grid, QuadProjection &projection,
                             bool sites, bool registration)
{
    FILE *site_file = sites ? G_fopen_sites_new(name) : nullptr;
    if (sites && !site_file)
        G_fatal_error("Unable to create sites file <%s>", name);
    FILE *reg_file = registration ? G_fopen_new("reg", name) : nullptr;
    if (registration && !reg_file)
        G_fatal_error("Unable to create registration file <%s>", name);

    /* Write each corner point in row order. */
    for (int row = 0; row <= grid.rows; ++row) {
        for (int column = 0; column <= grid.columns; ++column) {
            const QuadPoint point = projection.to_location(grid.point(row, column));
            if (reg_file)
                fprintf(reg_file, "  %10.2f  %10.2f\n", point.x, point.y);
            if (site_file) {
                if (projection.is_geographic())
                    fprintf(site_file, "%.15g|%.15g|1\n", point.x, point.y);
                else
                    fprintf(site_file, "%.0f|%.0f|1\n", std::trunc(point.x), std::trunc(point.y));
            }
        }
    }

    const bool sites_finished = close_points(site_file);
    const bool registration_finished = close_points(reg_file);
    if (!sites_finished || !registration_finished)
        G_fatal_error("Unable to finish quadrangle points for <%s>", name);
}

void print_quad_report(FILE *output, const QuadGrid &grid, QuadProjection &projection,
                       bool encompass)
{
    fprintf(output, "\n%30s\n", "QUAD POINTS");
    fprintf(output, "\n         Spheroid Type Used: '%s'\n\n", projection.spheroid().c_str());
    fputs("         Lon             Lat               Easting       Northing\n"
          "         ---             ---               -------       --------\n", output);

    /* Report the geographic and projected coordinates of each grid point. */
    for (int row = 0; row <= grid.rows; ++row) {
        for (int column = 0; column <= grid.columns; ++column) {
            const QuadPoint geographic = grid.point(row, column);
            const QuadPoint point = projection.to_location(geographic);
            char lon[80], lat[80];
            G_lon_format(geographic.x / quad_seconds_per_degree, lon);
            G_lat_format(geographic.y / quad_seconds_per_degree, lat);
            fprintf(output, " %d)   %-15s  %-15s    %10.2f    %10.2f\n",
                    column + 1, lon, lat, point.x, point.y);
        }
        fputc('\n', output);
    }
    if (encompass)
        fputs("\n These quad points encompass the area.\n"
              "\n Widen the region to see the results.\n", output);
}
