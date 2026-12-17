#ifndef GRASS_BUBBLE_GEOMETRY_H
#define GRASS_BUBBLE_GEOMETRY_H

#include <array>

struct BubbleOutline
{
    static constexpr int vertices = 361;
    std::array<double, vertices> east;
    std::array<double, vertices> north;
};

double bubble_radius(double value, double minimum, double maximum, double largest_radius);
BubbleOutline bubble_outline(double east, double north, double radius);

#endif
