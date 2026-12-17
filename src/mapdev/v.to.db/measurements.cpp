#include "measurements.h"

#include <memory>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace
{
class Measurements
{
public:
    Measurements(Map_info &map, Categories *labels) : map_(map), labels_(labels)
    {
    }

    void record(int attribute, double first = 0, double second = 0)
    {
        if (attribute < 0 || attribute > map_.n_atts)
            throw std::runtime_error("Invalid category attribute in the vector topology");

        // Unlabeled elements belong to category zero.
        const CELL category = attribute ? map_.Att[attribute].cat : 0;
        const std::pair<std::unordered_map<CELL, std::size_t>::iterator, bool> entry =
            by_category_.emplace(category, rows.size());
        if (entry.second)
            rows.push_back({category, 0, 0, 0,
                            labels_ ? G_get_cat(category, labels_) : ""});
        VectorMeasurement &row = rows[entry.first->second];
        ++row.count;
        row.first += first;
        row.second += second;
    }

    std::vector<VectorMeasurement> rows;

private:
    Map_info &map_;
    Categories *labels_;
    std::unordered_map<CELL, std::size_t> by_category_;
};

void measure_points(Map_info &map, line_pnts &points, Measure kind, Measurements &results)
{
    for (int index = 1; index <= map.n_lines; ++index)
    {
        const P_LINE &feature = map.Line[index];
        if (feature.type != DOT)
            continue;

        if (kind == Measure::coordinates)
        {
            if (V2_read_line(&map, &points, index) < 0 || points.n_points < 1)
                throw std::runtime_error("Unable to read a vector point");
            results.record(feature.att, points.x[0], points.y[0]);
        }
        else
            results.record(feature.att);
    }
}

void measure_lines(Map_info &map, line_pnts &points, Measure kind, Measurements &results)
{
    for (int index = 1; index <= map.n_lines; ++index)
    {
        const P_LINE &feature = map.Line[index];
        if (feature.type != LINE)
            continue;
        double length = 0;
        if (kind == Measure::length)
        {
            if (V2_read_line(&map, &points, index) < 0 || points.n_points < 2)
                throw std::runtime_error("Unable to read a vector line");
            for (int vertex = 1; vertex < points.n_points; ++vertex)
                length += G_distance(points.x[vertex - 1], points.y[vertex - 1],
                                     points.x[vertex], points.y[vertex]);
        }
        results.record(feature.att, length);
    }
}

void measure_areas(Map_info &map, line_pnts &points, Measure kind, Measurements &results)
{
    for (int index = 1; index <= map.n_areas; ++index)
    {
        const P_AREA &feature = map.Area[index];
        if (!AREA_ALIVE(&feature))
            continue;
        double size = 0;
        if (kind == Measure::area)
        {
            if (Vect_get_area_points(&map, index, &points) < 3)
                throw std::runtime_error("Unable to read a vector area");
            size = G_area_of_polygon(points.x, points.y, points.n_points);
            // Subtract the interior islands from the enclosing area.
            for (int island = 0; island < feature.n_isles; ++island)
            {
                if (Vect_get_isle_points(&map, feature.isles[island], &points) < 3)
                    throw std::runtime_error("Unable to read a vector island");
                size -= G_area_of_polygon(points.x, points.y, points.n_points);
            }
        }
        results.record(feature.att, size);
    }
}

double conversion(MeasureUnits unit, bool square)
{
    // Retain the original linear and area conversion factors.
    switch (unit)
    {
    case MeasureUnits::feet: return square ? 10.7639 : 3.2808;
    case MeasureUnits::kilometers: return square ? 1e-6 : 1e-3;
    case MeasureUnits::miles: return square ? 3.861e-7 : 6.213e-4;
    case MeasureUnits::acres: return square ? 2.471e-4 : 1.0;
    case MeasureUnits::hectares: return square ? 1e-4 : 1.0;
    case MeasureUnits::meters: return 1.0;
    }
    return 1.0;
}
}

std::vector<VectorMeasurement> measure_vector(Map_info &map, int types, Measure kind,
                                               MeasureUnits units, Categories *labels)
{
    if (kind == Measure::label && !labels)
        throw std::invalid_argument("Category labels are required for a label measurement");

    const std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> points(
        Vect_new_line_struct(), Vect_destroy_line_struct);
    if (!points)
        throw std::runtime_error("Unable to allocate vector measurement geometry");

    Measurements results(map, kind == Measure::label ? labels : nullptr);
    if (kind == Measure::length)
        G_begin_distance_calculations();
    if (kind == Measure::area)
        G_begin_polygon_area_calculations();

    // Preserve point, line, and area traversal order across category groups.
    if ((types & DOT) && kind != Measure::area && kind != Measure::length)
        measure_points(map, *points, kind, results);
    if ((types & LINE) && kind != Measure::area && kind != Measure::coordinates)
        measure_lines(map, *points, kind, results);
    if ((types & AREA) && kind != Measure::length && kind != Measure::coordinates)
        measure_areas(map, *points, kind, results);

    const double factor = conversion(units, kind == Measure::area);
    for (VectorMeasurement &row : results.rows)
    {
        row.first *= factor;
        row.second *= factor;
    }
    return std::move(results.rows);
}
