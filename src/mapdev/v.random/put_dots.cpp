/* %W% %G% */
/* put_dot.c 1.0 4/01/91
 * Output sites in a pseudo-random pattern within the polygon bounds.
 */
/* @(#)find_area.c 2.1 6/26/87 */

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <vector>

#include "gis.h"
#include "dots.h"

struct DotPoint
{
    double x;
    double y;
};

using Ring = std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)>;

enum class RingLocation { outside, inside, boundary };

static RingLocation locate(const line_pnts &ring, DotPoint point)
{
    bool inside = false;
    for (int i = 1; i < ring.n_points; ++i) {
        const double x = ring.x[i - 1], y = ring.y[i - 1];
        const double end_x = ring.x[i], end_y = ring.y[i];
        const double dx = end_x - x, dy = end_y - y;
        if (dx * (point.y - y) == dy * (point.x - x) &&
            point.x >= std::min(x, end_x) && point.x <= std::max(x, end_x) &&
            point.y >= std::min(y, end_y) && point.y <= std::max(y, end_y))
            return RingLocation::boundary;

        if ((y > point.y) != (end_y > point.y) && point.x < x + (point.y - y) * dx / dy)
            inside = !inside;
    }
    return inside ? RingLocation::inside : RingLocation::outside;
}

static bool inside_area(const std::vector<Ring> &rings, DotPoint point)
{
    /* A site must be inside the outer polygon and outside every island. */
    if (locate(*rings.front(), point) != RingLocation::inside)
        return false;
    for (std::size_t i = 1; i < rings.size(); ++i)
        if (locate(*rings[i], point) != RingLocation::outside)
            return false;
    return true;
}

static DotPoint perimeter_center(const line_pnts &ring)
{
    double weighted_x = 0.0, weighted_y = 0.0, perimeter = 0.0;
    for (int i = 1; i < ring.n_points; ++i) {
        const double x = ring.x[i - 1], y = ring.y[i - 1];
        const double dx = ring.x[i] - x, dy = ring.y[i] - y;
        const double length = std::hypot(dx, dy);
        weighted_x += length * (x + dx / 2);
        weighted_y += length * (y + dy / 2);
        perimeter += length;
    }
    return {weighted_x / perimeter, weighted_y / perimeter};
}

static int write_lattice(const P_AREA &bounds, const std::vector<Ring> &rings, DotPoint center,
                         double area, int requested, FILE *output)
{
    /* Size the lattice by polygon area while retaining the bounding box proportions. */
    const double width = bounds.E - bounds.W, height = bounds.N - bounds.S;
    const double spacing = std::sqrt(area / requested);
    const double columns = std::ceil(width / spacing);
    const double rows = std::ceil(height / spacing);
    const double limit = std::numeric_limits<int>::max() / 2;
    if (!(columns <= limit && rows <= limit))
        G_fatal_error("Too many candidate positions for the requested number of dots");

    const double dx = width / (columns + 0.1), dy = height / (rows + 0.1);
    const int left = static_cast<int>(std::ceil((bounds.W - center.x) / dx));
    const int right = static_cast<int>(std::floor((bounds.E - center.x) / dx));
    const int bottom = static_cast<int>(std::ceil((bounds.S - center.y) / dy));
    const int top = static_cast<int>(std::floor((bounds.N - center.y) / dy));
    const int last = std::max({-left, right, -bottom, top});

    int written = 0;
    const auto write_point = [&](int column, int row) {
        const DotPoint point = {center.x + column * dx, center.y + row * dy};
        if (written < requested && inside_area(rings, point)) {
            if (fprintf(output, "%.12f|%.12f|#%d\n", point.x, point.y, written) < 0)
                G_fatal_error("Unable to write a site for the dot map");
            ++written;
        }
    };

    /* Start at the center and walk the perimeter of each successive ring. */
    write_point(0, 0);
    const bool first_vertical = width > height;
    for (int radius = 1; radius <= last && written < requested; ++radius) {
        for (const bool vertical : {first_vertical, !first_vertical}) {
            const int fixed_min = vertical ? left : bottom;
            const int fixed_max = vertical ? right : top;
            const int moving_min = vertical ? bottom : left;
            const int moving_max = vertical ? top : right;
            const int inset = vertical == first_vertical ? 0 : 1;
            for (const int fixed : {radius, -radius}) {
                if (fixed < fixed_min || fixed > fixed_max)
                    continue;
                const int start = std::max(moving_min, -radius + inset);
                const int end = std::min(moving_max, radius - inset);
                for (int moving = start; moving <= end && written < requested; ++moving)
                    if (vertical)
                        write_point(fixed, moving);
                    else
                        write_point(moving, fixed);
            }
        }
    }
    return written;
}

DotAreaResult plot_area_dots(Map_info &map, int area, int requested, FILE *output)
{
    const P_AREA &polygon = map.Area[area];
    if (requested <= 0 || !polygon.alive || polygon.n_lines <= 0)
        return {0, 0};

    /* Read the exterior and island boundaries once per area. */
    std::vector<Ring> rings;
    rings.emplace_back(Vect_new_line_struct(), Vect_destroy_line_struct);
    if (Vect_get_area_points(&map, area, rings.front().get()) < 4)
        G_fatal_error("Unable to read the boundary of area %d", area);

    for (int i = 0; i < polygon.n_isles; ++i) {
        rings.emplace_back(Vect_new_line_struct(), Vect_destroy_line_struct);
        if (Vect_get_isle_points(&map, polygon.isles[i], rings.back().get()) < 4)
            G_fatal_error("Unable to read an island boundary in area %d", area);
    }

    /* Measure the polygon without its islands, in map units and square meters. */
    double area_units = 0.0, area_meters = 0.0;
    for (std::size_t i = 0; i < rings.size(); ++i) {
        const line_pnts &ring = *rings[i];
        const double sign = i == 0 ? 1.0 : -1.0;
        area_units += sign * G_planimetric_polygon_area(ring.x, ring.y, ring.n_points);
        area_meters += sign * G_area_of_polygon(ring.x, ring.y, ring.n_points);
    }
    if (!(area_units > 0 && area_meters > 0) ||
        !std::isfinite(area_units) || !std::isfinite(area_meters))
        return {0, 0};
    if (!output)
        return {area_meters, 0};

    DotPoint center = perimeter_center(*rings.front());
    if (!inside_area(rings, center) &&
        Vect_get_point_in_area(&map, area, &center.x, &center.y) < 0)
        return {area_meters, 0};

    return {area_meters, write_lattice(polygon, rings, center, area_units, requested, output)};
}
