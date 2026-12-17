#ifndef GRASS_SPATIAL_HYPOTHESIS_H
#define GRASS_SPATIAL_HYPOTHESIS_H

#include "spatial_statistics.h"

struct SpatialDistribution
{
    SpatialStatistics mean;
    SpatialStatistics variance;
    SpatialStatistics z;
};

struct SpatialHypothesis
{
    SpatialDistribution randomization;
    SpatialDistribution normalization;
};

SpatialHypothesis spatial_hypothesis(const std::vector<double> &values,
                                     const PolygonNeighbors &neighbors,
                                     SpatialStatistics observed);

#endif
