#include "bubble_geometry.h"

#include <cmath>
#include <stdexcept>

double bubble_radius(double value, double minimum, double maximum, double largest_radius)
{
    if (maximum == minimum)
        return largest_radius;

    // The minimum site value maps to zero and the maximum to the chosen
    // radius. Normalize first to keep the resulting radius in range.
    const double span = maximum - minimum;
    if (std::isfinite(span))
        return ((value - minimum) / span) * largest_radius;
    return ((value / 2 - minimum / 2) / (maximum / 2 - minimum / 2)) * largest_radius;
}

BubbleOutline bubble_outline(double east, double north, double radius)
{
    const double radians_per_degree = std::acos(-1.0) / 180.0;
    BubbleOutline outline;
    // Each successive vertex represents one degree of arc.
    for (int degree = 0; degree < BubbleOutline::vertices - 1; ++degree)
    {
        const double angle = degree * radians_per_degree;
        outline.east[degree] = east + radius * std::cos(angle);
        outline.north[degree] = north + radius * std::sin(angle);
        if (!std::isfinite(outline.east[degree]) || !std::isfinite(outline.north[degree]))
            throw std::range_error("Bubble boundary coordinates are out of range");
    }

    // Close the circle with an exact copy of the starting vertex.
    outline.east.back() = outline.east.front();
    outline.north.back() = outline.north.front();
    return outline;
}
