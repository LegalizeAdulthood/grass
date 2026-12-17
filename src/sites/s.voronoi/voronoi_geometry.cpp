/* Rectangle segmentation follows Andrea Aime's April 2001 boundary code.
 * Split the rectangle at unique intersections so v.support can build
 * topology without a separate v.spag cleanup. */

#include "voronoi_geometry.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <istream>
#include <iterator>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <string>

namespace
{
struct Bisector
{
    double a;
    double b;
    double c;
};

struct Endpoints
{
    int left;
    int right;
};

bool coefficient(const char *text, double &value)
{
    char *end = nullptr;
    value = std::strtod(text, &end);
    return end != text && *end == '\0' && std::isfinite(value);
}

bool clip_axis(double offset, double slope, double minimum, double maximum,
               double &first, double &last)
{
    if (slope == 0)
        return offset >= minimum && offset <= maximum;
    double low = (minimum - offset) / slope;
    double high = (maximum - offset) / slope;
    if (low > high)
        std::swap(low, high);
    first = std::max(first, low);
    last = std::min(last, high);
    return first <= last;
}

double snap_boundary(double value, double low, double high)
{
    const double scale = std::max({std::abs(low), std::abs(high), high - low});
    const double tolerance = scale * std::numeric_limits<double>::epsilon() * 16;
    if (std::abs(value - low) <= tolerance)
        return low;
    if (std::abs(value - high) <= tolerance)
        return high;
    return std::clamp(value, low, high);
}

/* Find intersections of ax + by = c with the window. The sweep normalizes
 * either a or b to one. Empty endpoints extend the edge to the rectangle.
 * Use the same endpoint ordering as the sweep's plotter. */
bool clip_bisector(const Bisector &line, const Endpoints &ends, const Cell_head &window,
                   const std::map<int, SweepPoint> &vertices, VoronoiSegment &segment)
{
    const bool vertical_axis = line.a == 1.0;
    const bool reversed = vertical_axis && line.b >= 0.0;
    const int first_id = reversed ? ends.right : ends.left;
    const int last_id = reversed ? ends.left : ends.right;
    double first = vertical_axis ? window.south : window.west;
    double last = vertical_axis ? window.north : window.east;
    const auto along_axis = [vertical_axis](const SweepPoint &point) {
        return vertical_axis ? point.north : point.east;
    };
    const double start = first_id < 0 ? first : along_axis(vertices.at(first_id));
    const double finish = last_id < 0 ? last : along_axis(vertices.at(last_id));
    first = std::max(first, start);
    last = std::min(last, finish);
    const double slope = vertical_axis ? -line.b : -line.a;
    const double low = vertical_axis ? window.west : window.south;
    const double high = vertical_axis ? window.east : window.north;
    if (!clip_axis(line.c, slope, low, high, first, last) || first >= last)
        return false;

    const auto make_point = [&](double parameter, int id, double original) {
        const double dependent = slope * parameter + line.c;
        SweepPoint point = vertical_axis ? SweepPoint{dependent, parameter}
                                         : SweepPoint{parameter, dependent};
        if (id >= 0 && parameter == original)
            point = vertices.at(id);
        point.east = snap_boundary(point.east, window.west, window.east);
        point.north = snap_boundary(point.north, window.south, window.north);
        return point;
    };
    segment = {make_point(first, first_id, start), make_point(last, last_id, finish)};
    return segment[0].east != segment[1].east || segment[0].north != segment[1].north;
}

void append_border(std::vector<VoronoiSegment> &output, const std::set<double> &crossings,
                   double constant, bool horizontal)
{
    /* Sort boundary crossings, including its two corners. */
    std::set<double>::const_iterator previous = crossings.begin();
    for (std::set<double>::const_iterator next = std::next(previous); next != crossings.end();
         ++previous, ++next)
    {
        const SweepPoint start = horizontal ? SweepPoint{*previous, constant}
                                             : SweepPoint{constant, *previous};
        const SweepPoint end = horizontal ? SweepPoint{*next, constant}
                                           : SweepPoint{constant, *next};
        output.push_back({start, end});
    }
}
}

std::vector<VoronoiSegment> voronoi_segments(std::istream &input, const Cell_head &window)
{
    if (!(window.west < window.east && window.south < window.north))
        throw std::runtime_error("Invalid Voronoi region bounds");

    std::map<int, Bisector> bisectors;
    std::map<int, SweepPoint> vertices;
    std::map<int, Endpoints> edges;
    std::string line;
    while (std::getline(input, line))
    {
        int id = -1;
        if (line.compare(0, 5, "line(") == 0)
        {
            Bisector bisector{};
            char a[42], b[42];
            if (sscanf(line.c_str(), "line(%d) %41[^x]x+%41[^y]y=%lf", &id,
                       a, b, &bisector.c) != 4 || id < 0 ||
                !coefficient(a, bisector.a) || !coefficient(b, bisector.b) ||
                (bisector.a != 1.0 && bisector.b != 1.0) ||
                !std::isfinite(bisector.c) || !bisectors.emplace(id, bisector).second)
                throw std::runtime_error("Invalid Voronoi bisector");
        }
        else if (line.compare(0, 7, "vertex(") == 0)
        {
            SweepPoint vertex{};
            if (sscanf(line.c_str(), "vertex(%d) at %lf %lf", &id,
                       &vertex.east, &vertex.north) != 3 || id < 0 ||
                !std::isfinite(vertex.east) || !std::isfinite(vertex.north) ||
                !vertices.emplace(id, vertex).second)
                throw std::runtime_error("Invalid Voronoi vertex");
        }
        else if (line.compare(0, 2, "e ") == 0)
        {
            Endpoints ends{};
            if (sscanf(line.c_str(), "e %d %d %d", &id, &ends.left, &ends.right) != 3 ||
                id < 0 || ends.left < -1 || ends.right < -1)
                throw std::runtime_error("Invalid Voronoi edge");
            edges[id] = ends;
        }
    }
    if (input.bad())
        throw std::runtime_error("Cannot read sweep output");

    std::vector<VoronoiSegment> result;
    std::set<double> south{window.west, window.east}, north = south;
    std::set<double> west{window.south, window.north}, east = west;
    for (const std::pair<const int, Endpoints> &edge : edges)
    {
        VoronoiSegment segment{};
        if (!clip_bisector(bisectors.at(edge.first), edge.second, window, vertices, segment))
            continue;
        /* Remember the intersections to keep vector topology at the clip frame. */
        for (const SweepPoint &point : segment)
        {
            if (point.north == window.south)
                south.insert(point.east);
            if (point.north == window.north)
                north.insert(point.east);
            if (point.east == window.west)
                west.insert(point.north);
            if (point.east == window.east)
                east.insert(point.north);
        }
        result.push_back(segment);
    }
    append_border(result, north, window.north, true);
    append_border(result, south, window.south, true);
    append_border(result, east, window.east, false);
    append_border(result, west, window.west, false);
    return result;
}
