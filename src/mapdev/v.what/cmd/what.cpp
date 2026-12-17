#include "vector_query.h"

#include <cstdio>
#include <memory>
#include <stdexcept>

namespace
{
void category_report(const char *feature, Map_info &map, int attribute,
                     Categories *categories)
{
    if (attribute <= 0 || attribute > map.n_atts)
        std::printf("%s - Category <not tagged>\n", feature);
    else
    {
        const int category = map.Att[attribute].cat;
        const char *label = categories && categories->num > 0 ?
                            G_get_cat(category, categories) : "<not labeled>";
        std::printf("%s - Category %d %s\n", feature, category, label);
    }
}

double area_size(Map_info &map, int area)
{
    // Reuse the same point buffer for the outer area and each island.
    std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> points(
        Vect_new_line_struct(), Vect_destroy_line_struct);
    if (!points || Vect_get_area_points(&map, area, points.get()) < 0)
        throw std::runtime_error("Unable to read the vector area");

    double square_meters = G_area_of_polygon(points->x, points->y, points->n_points);
    const P_AREA &shape = map.Area[area];
    for (int index = 0; index < shape.n_isles; ++index)
    {
        if (Vect_get_isle_points(&map, shape.isles[index], points.get()) < 0)
            throw std::runtime_error("Unable to read a vector island");
        square_meters -= G_area_of_polygon(points->x, points->y, points->n_points);
    }
    return square_meters;
}
}

int report_vector_query(Map_info &map, Categories *categories,
                        double east, double north)
{
    Cell_head region{};
    G_get_set_window(&region);
    if (east < region.west || east >= region.east ||
        north <= region.south || north > region.north)
        return 0;

    const int line = dig_point_to_line(&map, east, north, -1);
    const int area = dig_point_to_area(&map, east, north);

    std::printf("\nUTM  - %9.2f %10.2f\n", east, north);
    if (!line && !area)
    {
        std::puts("Nothing Found.");
        return 3;
    }

    if (line)
        category_report("Line", map, map.Line[line].att, categories);
    if (area)
    {
        category_report("Area", map, map.Area[area].att, categories);

        // Area calculations use the active region's projection.
        const double square_meters = area_size(map, area);
        const double acres = square_meters * 10.763649 / 43560.0;
        std::printf("Size - Sq Meters: %.3f\t\tHectares: %.3f\n",
                    square_meters, square_meters / 10000.0);
        std::printf("           Acres: %.3f\t\tSq Miles: %.4f\n", acres, acres / 640.0);
    }
    return 2 + (line ? 1 : 0) + (area ? 3 : 0);
}
