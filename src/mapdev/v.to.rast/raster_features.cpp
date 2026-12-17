#include "raster_features.h"
#include "raster_page.h"

#include <algorithm>
#include <memory>
#include <stdexcept>
#include <utility>

namespace
{
using Points = std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)>;

Points allocate_points()
{
    Points points(Vect_new_line_struct(), Vect_destroy_line_struct);
    if (!points)
        throw std::runtime_error("Unable to allocate vector geometry");
    return points;
}

CELL category(const Map_info &map, int attribute)
{
    CELL result = 0;
    if (attribute < 0 || attribute > map.n_atts)
        throw std::runtime_error("Invalid rasterization attribute index");
    if (attribute)
        result = map.Att[attribute].cat;
    else
        G_set_c_null_value(&result, 1);
    return result;
}

bool labeled(CELL category)
{
    return !G_is_c_null_value(&category);
}

void area_points(Map_info &map, int area, line_pnts &points)
{
    if (Vect_get_area_points(&map, area, &points) < 3)
        throw std::runtime_error("Unable to read a polygon for rasterization");
}

bool equal_vertex(const line_pnts &a, int ai, const line_pnts &b, int bi)
{
    return a.x[ai] == b.x[bi] && a.y[ai] == b.y[bi];
}

bool same_ring(const line_pnts &a, const line_pnts &b)
{
    // The final point repeats the first. Rings can start at any vertex
    // and traverse their edges in either direction.
    const int vertices = a.n_points - 1;
    if (a.n_points != b.n_points || vertices < 3)
        return false;
    for (int start = 0; start < vertices; ++start)
    {
        if (!equal_vertex(a, 0, b, start))
            continue;
        for (int direction : {1, -1})
        {
            int index = 1;
            int other = start;
            for (; index < vertices; ++index)
            {
                other += direction;
                if (other < 0)
                    other = vertices - 1;
                else if (other == vertices)
                    other = 0;
                if (!equal_vertex(a, index, b, other))
                    break;
            }
            if (index == vertices)
                return true;
        }
    }
    return false;
}

bool same_area(Map_info &map, int first, int second, line_pnts &a, line_pnts &b)
{
    const P_AREA &left = map.Area[first];
    const P_AREA &right = map.Area[second];
    if (left.E != right.E || left.W != right.W || left.N != right.N ||
        left.S != right.S || left.n_isles != right.n_isles)
        return false;
    area_points(map, first, a);
    area_points(map, second, b);
    return same_ring(a, b);
}
}

VectorRasterFeatures::VectorRasterFeatures(Map_info &map) : map_(map)
{
    // Order areas by their outer polygon size. Smaller polygons and
    // unlabeled islands can replace cells from a larger enclosing area.
    G_begin_polygon_area_calculations();
    const Points points = allocate_points();
    for (int area = 1; area <= map_.n_areas; ++area)
    {
        if (!AREA_ALIVE(&map_.Area[area]))
            continue;
        area_points(map_, area, *points);
        areas_.push_back({{area, category(map_, map_.Area[area].att)},
                          G_area_of_polygon(points->x, points->y, points->n_points)});
    }
    std::stable_sort(areas_.begin(), areas_.end(),
        [](const Area &left, const Area &right) { return left.size > right.size; });

    // Identical areas are drawn only once. Prefer a labeled polygon over
    // an unlabeled copy so null cells do not erase the category.
    const Points previous = allocate_points();
    std::vector<Area> distinct;
    for (const Area &area : areas_)
    {
        if (!distinct.empty() && area.size == distinct.back().size &&
            same_area(map_, distinct.back().feature.index, area.feature.index,
                      *previous, *points))
        {
            G_warning("Identical vector areas %d and %d", distinct.back().feature.index,
                      area.feature.index);
            if (!labeled(distinct.back().feature.category) && labeled(area.feature.category))
                distinct.back() = area;
        }
        else
            distinct.push_back(area);
    }
    areas_ = std::move(distinct);

    for (int index = 1; index <= map_.n_lines; ++index)
    {
        const P_LINE &line = map_.Line[index];
        if (!LINE_ALIVE(&line))
            continue;
        const CELL value = category(map_, line.att);
        // Unlabeled lines and points leave existing pixels alone.
        if (labeled(value))
        {
            std::vector<Feature> &features = line.type == DOT ? points_ : lines_;
            features.push_back({index, value});
        }
    }

    for (int index = 1; index <= map_.n_atts; ++index)
    {
        const P_ATT &attribute = map_.Att[index];
        if (ATT_ALIVE(&attribute) && labeled(attribute.cat))
        {
            minimum_ = std::min(minimum_, attribute.cat);
            maximum_ = std::max(maximum_, attribute.cat);
        }
    }
}

void VectorRasterFeatures::draw(RasterPage &page) const
{
    const Points geometry = allocate_points();
    for (const Area &area : areas_)
    {
        page.set_category(area.feature.category);
        area_points(map_, area.feature.index, *geometry);
        if (G_plot_polygon(geometry->x, geometry->y, geometry->n_points) != 0)
            throw std::runtime_error("Unable to draw a vector area");
    }

    for (const Feature &line : lines_)
    {
        if (V2_read_line(&map_, geometry.get(), line.index) < 0)
            throw std::runtime_error("Unable to read a vector line for rasterization");

        page.set_category(line.category);
        for (int vertex = 1; vertex < geometry->n_points; ++vertex)
            G_plot_line2(geometry->x[vertex - 1], geometry->y[vertex - 1],
                         geometry->x[vertex], geometry->y[vertex]);
    }

    for (const Feature &point : points_)
    {
        if (V2_read_line(&map_, geometry.get(), point.index) < 0 || geometry->n_points < 1)
            throw std::runtime_error("Unable to read a vector point for rasterization");
        page.set_category(point.category);
        // Site features need only their first coordinate.
        G_plot_point(geometry->x[0], geometry->y[0]);
    }
}
