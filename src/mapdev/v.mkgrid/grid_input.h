#pragma once

#include <cerrno>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <string_view>

#include "grid_structs.h"

inline bool grid_input_ends_here(const char *end)
{
    while (std::isspace(static_cast<unsigned char>(*end)))
        ++end;
    return *end == '\0';
}

inline bool parse_grid_integer(const char *text, int &value)
{
    char *end;
    errno = 0;
    const long number = std::strtol(text, &end, 10);
    if (text == end || errno == ERANGE || !grid_input_ends_here(end) ||
        number < std::numeric_limits<int>::min() || number > std::numeric_limits<int>::max())
        return false;
    value = static_cast<int>(number);
    return true;
}

inline bool parse_grid_angle(const char *text, double &value)
{
    char *end;
    const double number = std::strtod(text, &end);
    if (text == end || !std::isfinite(number) || !grid_input_ends_here(end))
        return false;
    value = number;
    return true;
}

inline GridAttributes parse_grid_attributes(std::string_view name)
{
    if (name == "rows")
        return GridAttributes::rows;
    if (name == "cols")
        return GridAttributes::columns;
    if (name == "const")
        return GridAttributes::constant;
    return GridAttributes::none;
}
