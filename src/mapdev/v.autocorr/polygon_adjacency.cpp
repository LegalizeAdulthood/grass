#include "polygon_adjacency.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
double category_value(Categories &categories, CELL category)
{
    const char *text = G_get_cat(category, &categories);
    char *end = nullptr;
    const double value = std::strtod(text, &end);
    if (end == text || !std::isfinite(value))
        throw std::runtime_error("Expected a numeric label for category " +
                                 std::to_string(category));
    while (std::isspace(static_cast<unsigned char>(*end)))
        ++end;
    if (*end)
        throw std::runtime_error("Invalid numeric label for category " +
                                 std::to_string(category));
    return value;
}

int enclosing_area(const Map_info &map, int side)
{
    if (side >= 0)
        return side;

    // A negative boundary side refers to an island of the enclosing area.
    const long long island = -static_cast<long long>(side);
    if (island > map.n_isles || !ISLE_ALIVE(&map.Isle[island]))
        return 0;
    return map.Isle[island].area;
}
}

PolygonAdjacency read_polygon_adjacency(const Map_info &map, Categories &categories)
{
    PolygonAdjacency result;
    const std::size_t unobserved = static_cast<std::size_t>(map.n_areas);
    std::vector<std::size_t> index(unobserved + 1, unobserved);
    std::vector<std::pair<CELL, int>> observations;
    for (int area = 1; area <= map.n_areas; ++area)
    {
        const P_AREA &polygon = map.Area[area];
        if (!AREA_ALIVE(&polygon) || !polygon.att)
            continue;
        if (polygon.att < 0 || polygon.att > map.n_atts)
            throw std::runtime_error("Invalid category attached to a vector area");

        observations.emplace_back(map.Att[polygon.att].cat, area);
    }

    // Keep rows in category order while allowing sparse categories and
    // separate polygons that share a category.
    std::sort(observations.begin(), observations.end());
    for (const std::pair<CELL, int> &area : observations)
    {
        index[area.second] = result.values.size();
        result.values.push_back(category_value(categories, area.first));
    }

    result.neighbors.resize(result.values.size());
    for (int line = 1; line <= map.n_lines; ++line)
    {
        const P_LINE &boundary = map.Line[line];
        if (boundary.type != AREA)
            continue;
        const int left = enclosing_area(map, boundary.left);
        const int right = enclosing_area(map, boundary.right);
        if (left <= 0 || left > map.n_areas || right <= 0 || right > map.n_areas ||
            left == right || index[left] == unobserved || index[right] == unobserved)
            continue;

        result.neighbors[index[left]].push_back(index[right]);
        result.neighbors[index[right]].push_back(index[left]);
    }

    // Several boundaries can separate the same two polygons.
    for (std::vector<std::size_t> &neighbors : result.neighbors)
    {
        std::sort(neighbors.begin(), neighbors.end());
        neighbors.erase(std::unique(neighbors.begin(), neighbors.end()), neighbors.end());
    }
    return result;
}
