#ifndef GRASS_VECTOR_POLYGON_ADJACENCY_H
#define GRASS_VECTOR_POLYGON_ADJACENCY_H

#include "gis.h"
#include "Vect.h"

#include <cstddef>
#include <vector>

using PolygonNeighbors = std::vector<std::vector<std::size_t>>;

struct PolygonAdjacency
{
    std::vector<double> values;
    PolygonNeighbors neighbors;
};

PolygonAdjacency read_polygon_adjacency(const Map_info &map, Categories &categories);

#endif
