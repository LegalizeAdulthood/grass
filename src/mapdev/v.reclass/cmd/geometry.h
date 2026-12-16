#pragma once

#include "rule.h"

bool write_reclassified_vector(char *input, char *mapset, char *output,
                               const std::vector<ReclassRule> &rules,
                               bool area, bool dissolve);
