/*
 * Create the vector file of quadrangles line by line.
 * Latitude is north-south and longitude is east-west.
 * A quadrangle is not a square box in projected coordinates.
 * Written by the GRASS Team, Fall of 88, -mh.
 */
#include <cstdlib>

#include "Vect.h"
#include "quad_outputs.h"

static void init_quad_header(const Cell_head &window, dig_head &head)
{
    /* Use today's date and the configured organization when available. */
    const char *organization = std::getenv("GRASS_ORGANIZATION");
    G_strncpy(head.organization, organization ? organization : "GRASS Development Team",
              sizeof(head.organization) - 1);
    G_strncpy(head.date, G_date(), sizeof(head.date) - 1);
    head.your_name[0] = head.map_name[0] = head.source_date[0] = head.line_3[0] = '\0';
    head.orig_scale = 0;
    head.digit_thresh = head.map_thresh = 0.0;
    head.plani_zone = window.zone;

    /* Load the current window into the vector header. */
    head.W = window.west;
    head.E = window.east;
    head.S = window.south;
    head.N = window.north;
}

static void write_edge(Map_info &map, line_pnts *points, QuadPoint first, QuadPoint second)
{
    double x[] = {first.x, second.x};
    double y[] = {first.y, second.y};
    if (Vect_copy_xy_to_pnts(points, x, y, 2) < 0 ||
        Vect_write_line(&map, AREA, points) < 0)
        G_fatal_error("Unable to write a quadrangle boundary");
}

void create_quad_vector(char *name, const Cell_head &window, const QuadGrid &grid,
                        QuadProjection &projection)
{
    Map_info map = {};
    if (Vect_open_new(&map, name) < 0)
        G_fatal_error("Unable to create quadrangle vector <%s>", name);
    init_quad_header(window, map.head);
    line_pnts *points = Vect_new_line_struct();

    /* Write the east-west edges of the entire grid. */
    for (int row = 0; row <= grid.rows; ++row) {
        QuadPoint first = projection.to_location(grid.point(row, 0));
        for (int column = 1; column <= grid.columns; ++column) {
            const QuadPoint second = projection.to_location(grid.point(row, column));
            write_edge(map, points, first, second);
            first = second;
        }
    }

    /* Write the north-south edges of the entire grid. */
    for (int column = 0; column <= grid.columns; ++column) {
        QuadPoint first = projection.to_location(grid.point(0, column));
        for (int row = 1; row <= grid.rows; ++row) {
            const QuadPoint second = projection.to_location(grid.point(row, column));
            write_edge(map, points, first, second);
            first = second;
        }
    }

    Vect_destroy_line_struct(points);
    if (Vect_close(&map) != 0)
        G_fatal_error("Unable to finish writing quadrangle vector <%s>", name);
}
