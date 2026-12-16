#pragma once

#include <string>

#include "gis.h"
#include "gprojects.h"

inline constexpr double quad_seconds_per_degree = 3600;

struct QuadPoint
{
    double x;
    double y;
};

struct QuadGrid
{
    double longitude;  /* Southwest point in arcseconds. */
    double latitude;
    int longitude_step;
    int latitude_step;
    int rows;
    int columns;

    QuadPoint point(int row, int column) const;
};

class QuadProjection
{
public:
    explicit QuadProjection(const Cell_head &window);
    ~QuadProjection();

    QuadProjection(const QuadProjection &) = delete;
    QuadProjection &operator=(const QuadProjection &) = delete;

    QuadPoint to_geographic(QuadPoint point);
    QuadPoint to_location(QuadPoint point);

    const std::string &spheroid() const;
    bool is_geographic() const;

private:
    pj_info location = {};
    pj_info geographic = {};
    std::string spheroid_name;
};

QuadGrid calculate_quads(const Cell_head &window, QuadProjection &projection,
                         int longitude_step, int latitude_step, bool encompass);
