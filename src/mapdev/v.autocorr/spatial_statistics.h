#ifndef GRASS_SPATIAL_STATISTICS_H
#define GRASS_SPATIAL_STATISTICS_H

#include "polygon_adjacency.h"

struct SpatialStatistics
{
    double geary;
    double moran;
};

SpatialStatistics spatial_statistics(const std::vector<double> &values,
                                     const PolygonNeighbors &neighbors);

#endif
