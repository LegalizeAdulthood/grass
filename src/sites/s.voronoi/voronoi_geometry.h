#ifndef GRASS_SITE_VORONOI_GEOMETRY_H
#define GRASS_SITE_VORONOI_GEOMETRY_H

#include <array>
#include <iosfwd>
#include <vector>

#include "site_sweep.h"

using VoronoiSegment = std::array<SweepPoint, 2>;

std::vector<VoronoiSegment> voronoi_segments(std::istream &input, const Cell_head &window);

#endif
