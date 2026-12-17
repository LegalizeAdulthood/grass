#include "spatial_hypothesis.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>

namespace
{
constexpr int sample_count = 500;

long double kurtosis(const std::vector<double> &values)
{
    double scale = 0;
    for (double value : values)
        scale = std::max(scale, std::abs(value));
    if (scale == 0)
        throw std::invalid_argument("Hypothesis testing requires varied observations");

    long double mean = 0;
    for (double value : values)
        mean += static_cast<long double>(value) / scale;
    mean /= values.size();

    long double squared = 0;
    long double fourth = 0;
    for (double value : values)
    {
        const long double centered = static_cast<long double>(value) / scale - mean;
        const long double term = centered * centered;
        squared += term;
        fourth += term * term;
    }
    if (squared == 0)
        throw std::invalid_argument("Hypothesis testing requires varied observations");
    return (fourth / squared) * (values.size() / squared);
}

SpatialStatistics mean_of_samples(std::vector<double> sample, const PolygonNeighbors &neighbors,
                                  bool permute, std::mt19937 &generator)
{
    std::normal_distribution<double> normal;
    SpatialStatistics result{};
    // Both indices are invariant to the mean and variance of a common
    // normal sampling distribution. Standard normal draws suffice.
    for (int index = 0; index < sample_count; ++index)
    {
        if (permute)
            std::shuffle(sample.begin(), sample.end(), generator);
        else
            for (double &value : sample)
                value = normal(generator);
        const SpatialStatistics stats = spatial_statistics(sample, neighbors);
        result.geary += stats.geary;
        result.moran += stats.moran;
    }
    result.geary /= sample_count;
    result.moran /= sample_count;
    return result;
}

double z_score(double distance, double variance)
{
    return variance > 0 ? distance / std::sqrt(variance) :
                          std::numeric_limits<double>::quiet_NaN();
}
}

SpatialHypothesis spatial_hypothesis(const std::vector<double> &values,
                                     const PolygonNeighbors &neighbors,
                                     SpatialStatistics observed)
{
    if (values.size() != neighbors.size() || values.size() < 4)
        throw std::invalid_argument("Spatial hypothesis testing requires at least four areas");

    const long double n = values.size();
    const long double n_squared = n * n;
    long double weights = 0;
    long double adjacent_pairs = 0;
    for (const std::vector<std::size_t> &connections : neighbors)
    {
        const long double degree = connections.size();
        weights += degree;
        adjacent_pairs += degree * (degree - 1);
    }
    if (weights == 0)
        throw std::invalid_argument("Spatial hypothesis testing requires shared boundaries");

    const long double fourth_moment = kurtosis(values);
    const long double weights_squared = weights * weights;
    const long double pair_sum = weights + adjacent_pairs;
    const long double expected_moran = -1 / (n - 1);
    const long double moran_correction = expected_moran * expected_moran;

    // Variances under the normalization assumption.
    const long double normal_geary =
        ((weights + adjacent_pairs / 2) * (n - 1) - weights_squared / 2) /
        ((n + 1) * weights_squared / 4);
    const long double normal_moran =
        (-4 * n * pair_sum + 2 * n_squared * weights + 3 * weights_squared) /
        (weights_squared * (n_squared - 1)) - moran_correction;

    // Variances under randomization depend on the fourth central moment.
    const long double geary_weight_term =
        weights_squared * (-(n - 1) * (n - 1) * fourth_moment + n_squared - 3) / 2;
    const long double geary_degree_term =
        weights * (n - 1) * (-(n - 1) * fourth_moment + n_squared - 3 * n + 3);
    const long double geary_pair_term =
        pair_sum * (n - 1) * ((n_squared - n + 2) * fourth_moment - n_squared - 3 * n + 6) / 2;
    const long double random_geary =
        (geary_weight_term + geary_degree_term + geary_pair_term) /
        (n * (n - 2) * (n - 3) * weights_squared / 2);

    const long double moran_weight_term = 2 * n * (n_squared - 3 * n + 3) * weights;
    const long double moran_pair_term = -4 * pair_sum * n_squared + 3 * n * weights_squared;
    const long double moran_moment_term =
        -fourth_moment * (2 * (n_squared - n) * weights - 8 * n * pair_sum + 6 * weights_squared);
    const long double random_moran =
        (moran_weight_term + moran_pair_term + moran_moment_term) /
        ((n - 1) * (n - 2) * (n - 3) * weights_squared) - moran_correction;

    std::mt19937 generator;
    SpatialHypothesis result{};
    result.randomization.mean = mean_of_samples(values, neighbors, true, generator);
    result.normalization.mean = mean_of_samples(values, neighbors, false, generator);
    result.randomization.variance = {static_cast<double>(std::max(0.0L, random_geary)),
                                     static_cast<double>(std::max(0.0L, random_moran))};
    result.normalization.variance = {static_cast<double>(std::max(0.0L, normal_geary)),
                                     static_cast<double>(std::max(0.0L, normal_moran))};
    for (SpatialDistribution *distribution : {&result.randomization, &result.normalization})
    {
        distribution->z = {z_score(observed.geary - 1, distribution->variance.geary),
                           z_score(observed.moran - static_cast<double>(expected_moran),
                                   distribution->variance.moran)};
    }
    return result;
}
