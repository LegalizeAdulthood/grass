#ifndef GRASS_RECTIFICATION_H
#define GRASS_RECTIFICATION_H

#include <string>
#include <vector>

#include "imagery.h"

struct RectificationOutput
{
    int raster;
    std::string name;
};

void rectify_group(char *group_name, int order, const Ref &group,
                   const std::vector<RectificationOutput> &outputs, bool current);

#endif
