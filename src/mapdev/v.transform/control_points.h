#pragma once

#include <cstdio>
#include <istream>
#include <string>
#include <vector>

inline constexpr int minimum_control_points = 4;
inline constexpr int maximum_control_points = 10;

struct ControlPoint
{
    double source_x;
    double source_y;
    double target_x;
    double target_y;
};

enum class FitStatus { success, too_few_points, too_many_points, points_too_close };

struct ControlPointFit
{
    FitStatus status;
    std::vector<double> residuals;
    double rms;
};

bool parse_control_point(const std::string &record, ControlPoint &point);
std::vector<ControlPoint> read_control_points(std::istream &file);
ControlPointFit fit_control_points(const std::vector<ControlPoint> &points);
const char *control_fit_error(FitStatus status);
void print_transform_residuals(FILE *output, const std::vector<ControlPoint> &points,
                               const ControlPointFit &fit);
