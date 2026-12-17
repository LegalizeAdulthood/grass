#pragma once

#include <cstddef>
#include <iosfwd>
#include <vector>

struct RegressionData
{
    std::size_t variables = 0;
    std::vector<double> predictors;
    std::vector<double> observed;
};

struct RegressionFit
{
    std::vector<double> coefficients;
    std::vector<double> singular_values;
    std::vector<double> directions;
    std::vector<double> variance_factors;
};

struct RegressionSummary
{
    double mean;
    double sum_squares;
    double residual_squares;
    double r_squared;
    double adjusted_r_squared;
    double residual_variance;
    double correlation;
    double t_score;
};

bool read_regression_data(std::istream &input, RegressionData &data);
bool fit_regression(const std::vector<double> &design, const std::vector<double> &target,
                    RegressionFit &fit);
RegressionSummary summarize_regression(const std::vector<double> &observed,
                                       const std::vector<double> &predicted,
                                       std::size_t predictors);
