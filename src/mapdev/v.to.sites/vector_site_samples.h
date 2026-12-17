#ifndef GRASS_VECTOR_SITE_SAMPLES_H
#define GRASS_VECTOR_SITE_SAMPLES_H

#include "gis.h"
#include "Vect.h"

#include <cstddef>
#include <functional>
#include <optional>

struct VectorSiteSample
{
    double east;
    double north;
    std::optional<CELL> category;
};

using VectorSiteSink = std::function<void(const VectorSiteSample &sample)>;

bool vector_has_tagged_points(const Map_info &map);
std::size_t sample_vector_points(Map_info &map, const VectorSiteSink &write);
std::size_t sample_vector_vertices(Map_info &map, std::optional<double> maximum_spacing,
                                   const VectorSiteSink &write);

#endif
