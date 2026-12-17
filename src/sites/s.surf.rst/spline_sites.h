#ifndef GRASS_SPLINE_SITES_INPUT_H
#define GRASS_SPLINE_SITES_INPUT_H

#include <cstdio>
#include <memory>
#include <optional>

#include "gis.h"

struct SplineSites
{
    std::unique_ptr<FILE, decltype(&fclose)> source{nullptr, fclose};
    std::optional<TimeStamp> timestamp;
};

SplineSites open_spline_sites(char *name, int elevation, int smoothing);

#endif
