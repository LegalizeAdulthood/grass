#ifndef GRASS_SITE_SWEEP_CLIENT_H
#define GRASS_SITE_SWEEP_CLIENT_H

#include <filesystem>
#include <cstdio>
#include <vector>

#include "gis.h"
#include "Vect.h"

void initialize_sweep_header(dig_head &header, const Cell_head &region);

struct SweepPoint
{
    double east;
    double north;
};

std::vector<SweepPoint> sweep_points(FILE *input, Cell_head &region, bool all);

class SweepResult
{
public:
    SweepResult(const std::vector<SweepPoint> &points, const char *option);
    ~SweepResult();

    SweepResult(const SweepResult &) = delete;
    SweepResult &operator=(const SweepResult &) = delete;

    const std::filesystem::path &path() const { return output; }

private:
    std::filesystem::path output;
};

#endif
