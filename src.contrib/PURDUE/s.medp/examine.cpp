#include <algorithm>
#include <cmath>
#include <vector>

#include "Vect.h"
#include "local_proto.h"

/* Accept a rectangular grid after accounting for rotation. Keep the nodes
 * ordered by row, then column, and locate the row and column effect labels. */
int examine_grid(Map_info *map, int *rows, int *columns, double *east,
                 double *north, int verbose, double **row_effects,
                 double **column_effects, double *overall)
{
    if (map->n_nodes < 4)
        return 1;
    constexpr double half_pi = 1.57079632679489661923;
    const P_NODE &origin = map->Node[1];
    double angle = 0.0;
    for (int i = 1; i <= map->n_lines; ++i) {
        const P_LINE &edge = map->Line[i];
        if (edge.N1 <= 0 || edge.N2 <= 0 || edge.N1 == edge.N2)
            continue;
        const P_NODE &first = map->Node[edge.N1];
        const P_NODE &last = map->Node[edge.N2];
        angle = std::remainder(std::atan2(last.y - first.y, last.x - first.x),
                               half_pi);
        break;
    }
    if (verbose)
        fprintf(stderr, "Checking grid rotation: %.2f degrees\n", 90.0 * angle / half_pi);
    const double cos_angle = std::cos(angle);
    const double sin_angle = std::sin(angle);

    std::vector<double> sorted_x, sorted_y;
    sorted_x.reserve(map->n_nodes);
    sorted_y.reserve(map->n_nodes);
    for (int i = 1; i <= map->n_nodes; ++i) {
        const P_NODE &node = map->Node[i];
        const double x = node.x - origin.x;
        const double y = node.y - origin.y;
        sorted_x.push_back(x * cos_angle + y * sin_angle);
        sorted_y.push_back(y * cos_angle - x * sin_angle);
    }

    std::vector<double> grid_x = sorted_x;
    std::vector<double> grid_y = sorted_y;
    std::sort(grid_x.begin(), grid_x.end());
    std::sort(grid_y.begin(), grid_y.end());
    const double tolerance = 1e-8 * std::max(grid_x.back() - grid_x.front(),
                                             grid_y.back() - grid_y.front());
    if (!(tolerance > 0))
        return 1;
    const auto same_coordinate = [tolerance](double a, double b) {
        return std::fabs(a - b) <= tolerance;
    };
    grid_x.erase(std::unique(grid_x.begin(), grid_x.end(), same_coordinate), grid_x.end());
    grid_y.erase(std::unique(grid_y.begin(), grid_y.end(), same_coordinate), grid_y.end());
    if (grid_x.size() < 2 || grid_y.size() < 2 ||
        grid_x.size() * grid_y.size() != static_cast<size_t>(map->n_nodes))
        return 1;

    *rows = static_cast<int>(grid_y.size());
    *columns = static_cast<int>(grid_x.size());
    std::vector<bool> seen(map->n_nodes);
    for (int i = 0; i < map->n_nodes; ++i) {
        const int row = static_cast<int>(std::lower_bound(grid_y.begin(), grid_y.end(),
                                          sorted_y[i] - tolerance) - grid_y.begin());
        const int col = static_cast<int>(std::lower_bound(grid_x.begin(), grid_x.end(),
                                          sorted_x[i] - tolerance) - grid_x.begin());
        if (row >= *rows || col >= *columns)
            return 1;
        const int index = row * *columns + col;
        if (seen[index])
            return 1;
        seen[index] = true;
        east[index] = map->Node[i + 1].x;
        north[index] = map->Node[i + 1].y;
    }

    /* Put the effects just beyond the grid and rotate back to map coordinates. */
    const double x_out = grid_x.back() + grid_x.back() - grid_x[grid_x.size() - 2];
    const double y_out = grid_y.back() + grid_y.back() - grid_y[grid_y.size() - 2];
    const auto transform = [&](double x, double y, double *point) {
        point[0] = origin.x + x * cos_angle - y * sin_angle;
        point[1] = origin.y + x * sin_angle + y * cos_angle;
    };
    for (int row = 0; row < *rows; ++row)
        transform(x_out, grid_y[row], row_effects[row]);
    for (int col = 0; col < *columns; ++col)
        transform(grid_x[col], y_out, column_effects[col]);
    transform(x_out, y_out, overall);
    return 0;
}
