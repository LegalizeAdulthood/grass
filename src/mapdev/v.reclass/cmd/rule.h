#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "gis.h"

struct ReclassRange
{
    CELL low;
    CELL high;
};

struct ReclassRule
{
    std::vector<ReclassRange> ranges;
    CELL category = 0;
    std::string label;
};

enum class ReclassInput { blank, help, end, rule, invalid };

/* parse.cpp */
ReclassInput parse_reclass_rule(std::string_view line, ReclassRule &rule);
CELL reclass_category(const std::vector<ReclassRule> &rules, CELL category);
