#pragma once

#include <vector>

struct VolumeSite
{
    double east;
    double north;
    double elevation;
    double value;
};

std::vector<VolumeSite> read_volume_sites(char *name, int field);
