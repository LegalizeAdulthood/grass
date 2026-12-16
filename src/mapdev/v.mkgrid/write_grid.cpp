#include <cmath>
#include <cstdlib>
#include <limits>

#include "Vect.h"
#include "grid_structs.h"

GridTransform::GridTransform(const GridDescription &description)
    : grid(description)
{
    const double radians = std::remainder(grid.angle, 360.0) * std::acos(-1.0) / 180.0;
    cosine = std::cos(radians);
    sine = std::sin(radians);
}

/* Translate to the origin, rotate, then translate back. */
GridPoint GridTransform::point(double column, double row) const
{
    const double x = column * grid.length;
    const double y = row * grid.width;
    return {grid.origin_x + x * cosine - y * sine, grid.origin_y + x * sine + y * cosine};
}

static void init_header(const Cell_head &window, dig_head &head)
{
    /* Use the current date and the configured organization when available. */
    const char *organization = std::getenv("GRASS_ORGANIZATION");
    G_strncpy(head.organization, organization ? organization : "GRASS Development Team",
              sizeof(head.organization) - 1);
    G_strncpy(head.date, G_date(), sizeof(head.date) - 1);
    G_strncpy(head.your_name, "v.mkgrid", sizeof(head.your_name) - 1);
    head.map_name[0] = head.source_date[0] = head.line_3[0] = '\0';
    head.orig_scale = head.plani_zone = 0;
    head.digit_thresh = head.map_thresh = 0;

    /* Load the current window into the initial vector header. */
    head.W = window.west;
    head.E = window.east;
    head.S = window.south;
    head.N = window.north;
}

static void write_edge(Map_info &map, line_pnts *points, GridPoint first, GridPoint last)
{
    double xs[] = {first.x, last.x};
    double ys[] = {first.y, last.y};
    if (Vect_copy_xy_to_pnts(points, xs, ys, 2) < 0 ||
        Vect_write_line(&map, AREA, points) < 0)
        G_fatal_error("Unable to write a grid boundary");
}

static void write_grid(Map_info &map, const GridDescription &grid,
                       const GridTransform &transform, bool quiet)
{
    line_pnts *points = Vect_new_line_struct();

    /*
     * Draw east-west edges in thirds. In latitude-longitude, each segment
     * must stay shorter than half a revolution around the globe.
     */
    if (!quiet)
        fputs("\n Writing out vector rows...", stdout);
    const int sections = grid.columns * 3;
    for (int row = 0; row <= grid.rows; ++row)
        for (int section = 0; section < sections; ++section)
            write_edge(map, points, transform.point(section / 3.0, row),
                       transform.point((section + 1) / 3.0, row));

    /* Write the north-south edges of the entire grid. */
    if (!quiet)
        fputs("\n Writing out vector columns...", stdout);
    for (int column = 0; column <= grid.columns; ++column)
        for (int row = 0; row < grid.rows; ++row)
            write_edge(map, points, transform.point(column, row), transform.point(column, row + 1));

    Vect_destroy_line_struct(points);
}

void create_vector_grid(char *name, const GridDescription &grid, const Cell_head &window,
                        GridAttributes attributes, CELL value, bool quiet)
{
    const long long cells = static_cast<long long>(grid.rows) * grid.columns;
    const int max_lines = std::numeric_limits<int>::max();
    if (grid.rows <= 0 || grid.columns <= 0 || cells > max_lines ||
        4 * cells + 3LL * grid.columns + grid.rows > max_lines)
        G_fatal_error("Invalid grid size for %d rows and %d columns", grid.rows, grid.columns);
    if (!std::isfinite(grid.angle) || !std::isfinite(grid.length) || !std::isfinite(grid.width) ||
        grid.length <= 0 || grid.width <= 0)
        G_fatal_error("Grid cell dimensions and rotation must be finite, with positive dimensions");
    if (attributes == GridAttributes::constant && !value)
        G_fatal_error("A constant grid category must be nonzero");

    const GridTransform transform(grid);
    const double columns[] = {0.0, static_cast<double>(grid.columns)};
    const double rows[] = {0.0, static_cast<double>(grid.rows)};
    for (const double column : columns)
        for (const double row : rows) {
            const GridPoint corner = transform.point(column, row);
            if (!std::isfinite(corner.x) || !std::isfinite(corner.y))
                G_fatal_error("Grid coordinates are outside the supported range");
        }

    if (G_legal_filename(name) != 1)
        G_fatal_error("Illegal vector name <%s>", name);
    if (G_find_vector2(name, G_mapset()))
        G_fatal_error("Vector map <%s> already exists in the current mapset", name);

    Map_info map = {};
    if (Vect_open_new(&map, name) < 0)
        G_fatal_error("Unable to create vector grid <%s>", name);

    /* Initialize the digit vector header before writing the grid. */
    if (!quiet)
        fputs("\n Creating vector header...\n Creating vector grid...", stdout);
    init_header(window, map.head);
    write_grid(map, grid, transform, quiet);
    if (Vect_close(&map) != 0)
        G_fatal_error("Unable to finish writing vector grid <%s>", name);

    if (attributes != GridAttributes::none)
        write_grid_attributes(name, grid, transform, attributes, value);
    if (!quiet)
        fputs("\n Finished\n\n", stdout);
}
