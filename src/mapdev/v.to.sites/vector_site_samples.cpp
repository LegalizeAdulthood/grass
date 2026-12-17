#include "vector_site_samples.h"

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
