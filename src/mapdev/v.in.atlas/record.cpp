#include "atlas.h"

#include <cmath>
#include <iomanip>
#include <sstream>

bool atlas_header(const std::string &record, std::string &label, int &count)
{
    std::istringstream fields(record);
    std::string primary, secondary;
    char comma;
    if (fields.peek() != '"' || !(fields >> std::quoted(primary) >> comma) ||
        comma != ',')
        return false;
    fields >> std::ws;
    if (fields.peek() != '"' || !(fields >> std::quoted(secondary) >> comma >> count) ||
        comma != ',' || count == 0 || count < -10000 || count > 10000)
        return false;
    fields >> std::ws;
    if (!fields.eof())
        return false;
    label = primary;
    if (!secondary.empty() && secondary != primary)
        label += ':' + secondary;
    return true;
}

bool atlas_coordinate(const char *record, double &x, double &y)
{
    std::istringstream fields(record);
    char comma;
    if (!(fields >> x >> comma >> y) || comma != ',' ||
        !std::isfinite(x) || !std::isfinite(y))
        return false;
    fields >> std::ws;
    return fields.eof();
}
