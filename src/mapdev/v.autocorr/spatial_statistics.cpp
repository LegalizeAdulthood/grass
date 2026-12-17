#include "spatial_statistics.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

SpatialStatistics spatial_statistics(const std::vector<double> &values,
                                     const PolygonNeighbors &neighbors)
{
    if (values.size() != neighbors.size())
        throw std::invalid_argument("Spatial values and adjacency do not have the same size");

    // Both statistics are invariant to a common scale. Normalize before
    // centering to avoid overflow when values have large magnitudes.
    double scale = 0;
    for (double value : values)
    {
        if (!std::isfinite(value))
            throw std::invalid_argument("A spatial observation is not finite");
        scale = std::max(scale, std::abs(value));
    }
    if (values.size() < 2 || scale == 0)
        return {};

    std::vector<long double> centered;
    centered.reserve(values.size());
    for (double value : values)
        centered.push_back(static_cast<long double>(value) / scale);
    const long double count = values.size();
    const long double mean =
        std::accumulate(centered.begin(), centered.end(), 0.0L) / count;
    long double variance = 0;
    for (long double &value : centered)
    {
        value -= mean;
        variance += value * value;
    }
    if (variance == 0)
        return {};

    long double weights = 0;
    long double geary = 0;
    long double moran = 0;
    for (std::size_t index = 0; index < centered.size(); ++index)
    {
        for (std::size_t neighbor : neighbors[index])
        {
            if (neighbor >= centered.size())
                throw std::invalid_argument("A spatial neighbor index is out of range");
            const long double difference = centered[index] - centered[neighbor];
            geary += difference * difference;
            moran += centered[index] * centered[neighbor];
        }
        weights += neighbors[index].size();
    }

    // A map with no shared boundaries has no spatial weight.
    if (weights == 0)
        return {};
    return {static_cast<double>((count - 1) * geary / (2 * weights * variance)),
            static_cast<double>(count * moran / (weights * variance))};
}
