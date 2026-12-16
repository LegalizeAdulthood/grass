#pragma once

#include <functional>

#include "rule.h"

struct ReclassGeometryOptions
{
    int types;
    bool dissolve;
    bool keep_unmapped_boundaries;
};

int write_reclassified_geometry(char *input, char *mapset, char *output,
                                const std::function<CELL(CELL)> &lookup,
                                const ReclassGeometryOptions &options);

bool write_reclassified_vector(char *input, char *mapset, char *output,
                               const std::vector<ReclassRule> &rules,
                               bool area, bool dissolve);
