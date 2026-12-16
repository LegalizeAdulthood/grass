#include <cstdlib>
#include <limits>

#include "local_proto.h"

struct Candidate
{
    int index = 0;
    double distance = std::numeric_limits<double>::infinity();
};

static bool eligible(const Map_info &map, const P_NODE &node, const std::vector<int> &categories,
                     int category)
{
    /* Skip nodes that are not an endpoint or are already labeled differently. */
    if (node.n_lines != 1)
        return false;
    const int line = std::abs(node.lines[0]);
    return (map.Line[line].type == LINE || map.Line[line].type == AREA) &&
           (!categories[line] || categories[line] == category);
}

static double distance_to_side(const P_NODE &node, const line_pnts &points, int side)
{
    return dig_distance2_point_to_line(node.x, node.y, points.x[side], points.y[side],
                                      points.x[side + 1], points.y[side + 1]);
}

static void consider(Candidate &best, int index, double distance)
{
    if (distance < best.distance)
        best = {index, distance};
}

static LabelEndpoints match_corridors(const Map_info &map, const line_pnts &points,
                                       const std::vector<int> &categories, int category)
{
    constexpr double a_outer = 0.35;
    constexpr double a_inner = 0.10;
    constexpr double b_outer = 0.25;
    constexpr double b_inner = 0.35;

    const double *x = points.x;
    const double *y = points.y;
    const double dx = x[3] - x[4];
    const double dy = y[3] - y[4];
    double ax[] = {x[0] - dx * a_outer, x[1] - dx * a_outer, x[1] + dx * a_inner,
                   x[0] + dx * a_inner, x[0] - dx * a_outer};
    double ay[] = {y[0] - dy * a_outer, y[1] - dy * a_outer, y[1] + dy * a_inner,
                   y[0] + dy * a_inner, y[0] - dy * a_outer};
    double bx[] = {x[3] - dx * b_inner, x[2] - dx * b_inner, x[2] + dx * b_outer,
                   x[3] + dx * b_outer, x[3] - dx * b_inner};
    double by[] = {y[3] - dy * b_inner, y[2] - dy * b_inner, y[2] + dy * b_outer,
                   y[3] + dy * b_outer, y[3] - dy * b_inner};
    line_pnts a = {ax, ay, 5, 5};
    line_pnts b = {bx, by, 5, 5};

    Candidate first, second;
    for (int index = 1; index <= map.n_nodes; ++index) {
        const P_NODE &node = map.Node[index];
        if (!eligible(map, node, categories, category))
            continue;
        if (dig_point_in_poly(node.x, node.y, &a))
            consider(first, index, distance_to_side(node, points, 0));
        if (dig_point_in_poly(node.x, node.y, &b))
            consider(second, index, distance_to_side(node, points, 2));
    }
    if (first.index && first.index == second.index) {
        if (first.distance <= second.distance)
            second.index = 0;
        else
            first.index = 0;
    }
    return {first.index, second.index};
}

LabelEndpoints contour_endpoints(const Map_info &map, const P_LINE &outline,
                                 const line_pnts &points, const std::vector<int> &categories,
                                 int category)
{
    LabelEndpoints endpoints = match_corridors(map, points, categories, category);
    const double height = outline.N - outline.S;
    const double width = outline.E - outline.W;

    /* If a corridor missed an endpoint, keep the best node from the earliest box. */
    for (int pass = 0; pass < 10 && (!endpoints.first || !endpoints.second); ++pass) {
        const double north = outline.N + pass * 0.5 * height;
        const double south = outline.S - pass * 0.5 * height;
        const double east = outline.E + pass * 0.5 * width;
        const double west = outline.W - pass * 0.5 * width;
        const double missing = std::numeric_limits<double>::infinity();
        Candidate first, second;

        for (int index = 1; index <= map.n_nodes; ++index) {
            if (index == endpoints.first || index == endpoints.second)
                continue;
            const P_NODE &node = map.Node[index];
            if (!eligible(map, node, categories, category))
                continue;

            /* Skip nodes outside the expanded box. */
            if (node.y < south || node.y > north || node.x < west || node.x > east)
                continue;
            const double a = endpoints.first ? missing : distance_to_side(node, points, 0);
            const double b = endpoints.second ? missing : distance_to_side(node, points, 2);
            if (a <= b)
                consider(first, index, a);
            else
                consider(second, index, b);
        }
        if (!endpoints.first)
            endpoints.first = first.index;
        if (!endpoints.second)
            endpoints.second = second.index;
    }
    return endpoints;
}
