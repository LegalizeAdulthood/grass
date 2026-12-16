/*
 * Create windows from projected quadrangle corners. A quadrangle is
 * not a square box in projected coordinates.
 * Written by the GRASS Team, Fall of 88, -mh.
 */
#include <algorithm>
#include <cmath>
#include <string>

#include "quad_outputs.h"

static Cell_head quad_window(const Cell_head &base, const QuadPoint (&corners)[4])
{
    double north = corners[0].y, south = corners[0].y;
    double east = corners[0].x, west = corners[0].x;
    for (const QuadPoint corner : corners) {
        north = std::max(north, corner.y);
        south = std::min(south, corner.y);
        east = std::max(east, corner.x);
        west = std::min(west, corner.x);
    }

    /* Align the window to the current region's cell resolution. */
    constexpr double tolerance = 1e-10;
    Cell_head region = base;
    region.north = base.south + std::ceil((north - base.south) / base.ns_res - tolerance) * base.ns_res;
    region.south = base.south + std::floor((south - base.south) / base.ns_res + tolerance) * base.ns_res;
    region.east = base.west + std::ceil((east - base.west) / base.ew_res - tolerance) * base.ew_res;
    region.west = base.west + std::floor((west - base.west) / base.ew_res + tolerance) * base.ew_res;
    return region;
}

void create_quad_windows(const Cell_head &window, const QuadGrid &grid, QuadProjection &projection)
{
    if (window.ns_res <= 0 || window.ew_res <= 0)
        G_fatal_error("The current region must have positive resolution");
    char element[] = "windows";
    G_make_mapset_element(element);

    /* Use all four corners of each quadrangle so the saved region encloses it. */
    for (int row = 0; row < grid.rows; ++row) {
        for (int column = 0; column < grid.columns; ++column) {
            const QuadPoint corners[] = {
                projection.to_location(grid.point(row, column)),
                projection.to_location(grid.point(row, column + 1)),
                projection.to_location(grid.point(row + 1, column)),
                projection.to_location(grid.point(row + 1, column + 1))
            };
            Cell_head region = quad_window(window, corners);
            std::string name = "quad." + std::to_string(row * grid.columns + column + 1);
            const char *problem = G_adjust_Cell_head(&region, 0, 0);
            if (problem)
                G_fatal_error("Unable to align region <%s>: %s", name.c_str(), problem);
            if (G_internal_put_window(&region, element, name.data()) < 0)
                G_fatal_error("Unable to write region <%s>", name.c_str());
        }
    }
}
