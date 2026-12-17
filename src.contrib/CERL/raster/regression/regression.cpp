#include "regression.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <sstream>
#include <string>
#include "gis.h"

bool read_regression_data(std::istream &input, RegressionData &data)
{
    RegressionData records;
    std::string line;
    while (std::getline(input, line)) {
        std::istringstream record(line);
        record >> std::ws;
        if (record.eof())
            continue;
        std::vector<double> values;
        double value;
        while (record >> value) {
            if (!std::isfinite(value))
                return false;
            values.push_back(value);
            record >> std::ws;
            if (record.eof())
                break;
        }
        if (!record.eof() || values.size() < 2)
            return false;
        if (records.variables == 0)
            records.variables = values.size() - 1;
        else if (values.size() != records.variables + 1)
            return false;

        /* The last column is the observed value. */
        records.observed.push_back(values.back());
        records.predictors.insert(records.predictors.end(), values.begin(), values.end() - 1);
    }
    if (!input.eof() || records.observed.empty())
        return false;
    data = std::move(records);
    return true;
}

bool fit_regression(const std::vector<double> &design, const std::vector<double> &target,
                    RegressionFit &fit)
{
    if (target.empty() || design.size() % target.size() != 0)
        return false;
    constexpr std::size_t maximum = std::numeric_limits<int>::max();
    const std::size_t terms = design.size() / target.size();
    if (terms == 0 || terms > target.size() || target.size() > maximum)
        return false;
    const int rows = static_cast<int>(target.size());
    const int columns = static_cast<int>(terms);

    std::vector<double> u = design;
    std::vector<double> rhs = target;
    RegressionFit result;
    result.coefficients.resize(terms);
    result.singular_values.resize(terms);
    result.variance_factors.resize(terms);
    result.directions.resize(terms * terms);
    std::vector<double *> left(rows), right(columns);
    for (int row = 0; row < rows; ++row)
        left[row] = u.data() + row * terms;
    for (int col = 0; col < columns; ++col)
        right[col] = result.directions.data() + col * terms;

    double *const w = result.singular_values.data();
    if (G_svdcmp(left.data(), rows, columns, w, right.data()) < 0)
        return false;

    /* Keep the truncation threshold used by the original CERL fit. */
    const double threshold = *std::max_element(w, w + columns) * 1.0e-8;
    for (int col = 0; col < columns; ++col)
        if (w[col] < threshold)
            w[col] = 0.0;
    if (G_svbksb(left.data(), w, right.data(), rows, columns, rhs.data(),
                 result.coefficients.data()) < 0)
        return false;

    for (int column = 0; column < columns; ++column)
        for (int j = 0; j < columns; ++j)
            if (w[j] != 0.0) {
                const double value = right[column][j] / w[j];
                result.variance_factors[column] += value * value;
            }
    if (!std::all_of(result.coefficients.begin(), result.coefficients.end(),
                     [](double value) { return std::isfinite(value); }))
        return false;
    fit = std::move(result);
    return true;
}

RegressionSummary summarize_regression(const std::vector<double> &observed,
                                       const std::vector<double> &predicted,
                                       std::size_t predictors)
{
    RegressionSummary summary{};
    const std::size_t count = observed.size();
    if (count == 0 || count != predicted.size())
        return summary;

    summary.mean = std::accumulate(observed.begin(), observed.end(), 0.0) / count;
    const double fit_mean = std::accumulate(predicted.begin(), predicted.end(), 0.0) / count;
    double fitted_squares = 0.0;
    double cross = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
        const double measured = observed[i] - summary.mean;
        const double fitted = predicted[i] - fit_mean;
        const double residual = observed[i] - predicted[i];
        summary.sum_squares += measured * measured;
        summary.residual_squares += residual * residual;
        fitted_squares += fitted * fitted;
        cross += measured * fitted;
    }

    if (summary.sum_squares > 0.0) {
        const double remainder = summary.residual_squares / summary.sum_squares;
        summary.r_squared = 1.0 - remainder;
        if (count > predictors + 1)
            summary.adjusted_r_squared = 1.0 -
                static_cast<double>(count - 1) / (count - predictors - 1) * remainder;
        if (fitted_squares > 0.0)
            summary.correlation = std::clamp(
                cross / std::sqrt(summary.sum_squares * fitted_squares), -1.0, 1.0);
    }
    if (count > predictors + 1)
        summary.residual_variance = summary.residual_squares / (count - predictors - 1);
    const double correlation_remaining = 1.0 - summary.correlation * summary.correlation;
    if (count > 2 && correlation_remaining > 0.0)
        summary.t_score = summary.correlation * std::sqrt((count - 2) / correlation_remaining);

    return summary;
}
