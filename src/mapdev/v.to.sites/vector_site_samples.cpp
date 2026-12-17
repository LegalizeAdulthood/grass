#include "vector_site_samples.h"

#include <cmath>
#include <cstdlib>
#include <limits>
#include <memory>
#include <stdexcept>

namespace
{
const P_ATT *vector_attribute(const Map_info &map, int index)
{
    if (!index)
        return nullptr;
    if (index < 0 || index > map.n_atts)
        throw std::runtime_error("Invalid vector attribute index");
    return &map.Att[index];
}
}

bool vector_has_tagged_points(const Map_info &map)
{
    // A point-only sites file uses binary coordinates when no points have tags.
    for (int index = 1; index <= map.n_lines; ++index)
        if (map.Line[index].type == DOT && map.Line[index].att)
            return true;
    return false;
}

std::size_t sample_vector_points(Map_info &map, const VectorSiteSink &write)
{
    const std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> geometry(
        Vect_new_line_struct(), Vect_destroy_line_struct);
    if (!geometry)
        throw std::runtime_error("Unable to allocate vector point geometry");
    std::size_t count = 0;

    for (int index = 1; index <= map.n_lines; ++index)
    {
        const P_LINE &feature = map.Line[index];
        if (feature.type != DOT)
            continue;

        if (const P_ATT *tag = vector_attribute(map, feature.att))
            write({tag->x, tag->y, tag->cat});
        else
        {
            // Use the geometry when the point has no tagged coordinates.
            if (V2_read_line(&map, geometry.get(), index) < 0 || geometry->n_points < 1)
                throw std::runtime_error("Unable to read a vector point");
            write({geometry->x[0], geometry->y[0], std::nullopt});
        }
        ++count;
    }
    return count;
}

namespace
{
std::size_t sample_feature_vertices(const line_pnts &points, CELL category,
                                    std::optional<double> maximum_spacing,
                                    const VectorSiteSink &write)
{
    std::size_t count = 0;
    for (int index = 1; index < points.n_points; ++index)
    {
        if (maximum_spacing)
        {
            const double dx = points.x[index] - points.x[index - 1];
            const double dy = points.y[index] - points.y[index - 1];
            const double sections = std::ceil(std::hypot(dx, dy) / *maximum_spacing);
            if (!std::isfinite(sections) || sections > std::numeric_limits<int>::max())
                throw std::runtime_error("Requested spacing requires too many vector samples");

            // Insert enough points that no interval is longer than dmax.
            for (int part = 1; part < static_cast<int>(sections); ++part)
            {
                const double fraction = part / sections;
                write({points.x[index - 1] + dx * fraction,
                       points.y[index - 1] + dy * fraction, category});
                ++count;
            }
        }
        // Shared endpoints are written once by the node pass.
        if (index + 1 < points.n_points)
        {
            write({points.x[index], points.y[index], category});
            ++count;
        }
    }
    return count;
}
}

std::size_t sample_vector_vertices(Map_info &map, std::optional<double> maximum_spacing,
                                   const VectorSiteSink &write)
{
    if (maximum_spacing && (!std::isfinite(*maximum_spacing) || *maximum_spacing <= 0))
        throw std::invalid_argument("Maximum vector sample spacing must be finite and positive");
    const std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> geometry(
        Vect_new_line_struct(), Vect_destroy_line_struct);
    if (!geometry)
        throw std::runtime_error("Unable to allocate vector geometry");

    std::size_t count = 0;
    for (int index = 1; index <= map.n_lines; ++index)
    {
        const P_LINE &feature = map.Line[index];
        if ((feature.type != LINE && feature.type != AREA) || !feature.att)
            continue;
        const P_ATT *tag = vector_attribute(map, feature.att);
        if (V2_read_line(&map, geometry.get(), index) < 0 || geometry->n_points < 2)
            throw std::runtime_error("Unable to read vector line vertices");
        count += sample_feature_vertices(*geometry, tag->cat, maximum_spacing, write);
    }
    for (int index = 1; index <= map.n_nodes; ++index)
    {
        const P_NODE &node = map.Node[index];
        if (!NODE_ALIVE(&node) || !node.lines || !node.n_lines)
            continue;

        // Use the category of the first incident line in topology order.
        const long long feature = std::abs(static_cast<long long>(node.lines[0]));
        if (!feature || feature > map.n_lines)
            throw std::runtime_error("Invalid line in vector node topology");
        const P_ATT *tag = vector_attribute(map, map.Line[feature].att);
        write({node.x, node.y, tag ? std::optional<CELL>(tag->cat) : std::nullopt});
        ++count;
    }
    return count;
}
