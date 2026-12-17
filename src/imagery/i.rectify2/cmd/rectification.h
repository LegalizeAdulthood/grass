#ifndef GRASS_RECTIFICATION_H
#define GRASS_RECTIFICATION_H

#include <functional>
#include <string>
#include <vector>

#include "imagery.h"

struct RectificationOutput
{
    int raster;
    std::string name;
};

class TargetLocation
{
public:
    explicit TargetLocation(char *group);
    ~TargetLocation();
    TargetLocation(const TargetLocation &) = delete;
    TargetLocation &operator=(const TargetLocation &) = delete;

    void select(bool target);
    Cell_head window{};

private:
    bool target_active = false;
};

using RasterTransform = std::function<bool(int row, int column, double &east, double &north)>;

void rectify_raster(TargetLocation &target, const Ref &group, const RectificationOutput &output,
                    const RasterTransform &transform, const char *program, int order = 0);

using RectificationWindowEditor = bool (*)(Cell_head &window);

void rectify_group(TargetLocation &target, char *group_name, int order, const Ref &group,
                   const std::vector<RectificationOutput> &outputs, bool current,
                   int reference = -1, RectificationWindowEditor edit = nullptr);

#endif
