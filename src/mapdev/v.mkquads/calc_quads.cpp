/*
 * Find the quadrangles that fit in the current geographic window.
 * Written by the GRASS Team, Fall of 88, -mh.
 */
#include <algorithm>
#include <cmath>
#include <limits>

#include "quad_structs.h"

QuadPoint QuadGrid::point(int row, int column) const
{
    return {longitude + static_cast<double>(column) * longitude_step,
            latitude + static_cast<double>(row) * latitude_step};
}

QuadGrid calculate_quads(const Cell_head &window, QuadProjection &projection,
                         int longitude_step, int latitude_step, bool encompass)
{
    if (longitude_step <= 0 || latitude_step <= 0)
        G_fatal_error("Quadrangle dimensions must be positive");

    /* Use the southwest and northeast corners of the current region. */
    const QuadPoint southwest = projection.to_geographic({window.west, window.south});
    QuadPoint northeast = projection.to_geographic({window.east, window.north});
    if (northeast.x < southwest.x)
        northeast.x += 360 * quad_seconds_per_degree;

    /* Find the closest aligned quad point inside each edge of the window. */
    constexpr double tolerance = 1e-10;
    const double south = std::min(southwest.y, northeast.y);
    const double north = std::max(southwest.y, northeast.y);
    double first_longitude = std::ceil(southwest.x / longitude_step - tolerance);
    double last_longitude = std::floor(northeast.x / longitude_step + tolerance);
    double first_latitude = std::ceil(south / latitude_step - tolerance);
    double last_latitude = std::floor(north / latitude_step + tolerance);

    /* The encompass option keeps the two-quad fringe around the window. */
    if (encompass) {
        first_longitude -= 2;
        last_longitude += 2;
        first_latitude -= 2;
        last_latitude += 2;
    }

    constexpr double pole = 90 * quad_seconds_per_degree;
    first_latitude = std::max(first_latitude, std::ceil(-pole / latitude_step));
    last_latitude = std::min(last_latitude, std::floor(pole / latitude_step));
    const double rows = last_latitude - first_latitude;
    const double cols = last_longitude - first_longitude;
    if (rows <= 0 || cols <= 0)
        G_fatal_error("The current region is too small to contain a quadrangle");
    if ((rows + 1) * (cols + 1) > std::numeric_limits<int>::max())
        G_fatal_error("The current region contains too many quadrangles");

    return {first_longitude * longitude_step, first_latitude * latitude_step,
            longitude_step, latitude_step, static_cast<int>(rows), static_cast<int>(cols)};
}
