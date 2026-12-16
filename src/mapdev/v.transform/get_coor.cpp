/*
****************************************************************************
*
* MODULE:       v.transform
* AUTHOR(S):    See other files as well...
*               Eric G. Miller <egm2@jps.net>
* PURPOSE:      To transform a vector layer's coordinates via a set of tie
*               points.
* COPYRIGHT:    (C) 2002 by the GRASS Development Team
*
*               This program is free software under the GNU General Public
*   	    	License (>=v2). Read the file COPYING that comes with GRASS
*   	    	for details.
*
*****************************************************************************/

/*
*  Read all the registration (map) coordinates in from the file.
*/

#include <cmath>
#include <sstream>
#include <stdexcept>

#include "control_points.h"

bool parse_control_point(const std::string &record, ControlPoint &point)
{
    std::istringstream values(record);
    if (!(values >> point.source_x >> point.source_y >> point.target_x >> point.target_y))
        return false;
    if (!std::isfinite(point.source_x) || !std::isfinite(point.source_y) ||
        !std::isfinite(point.target_x) || !std::isfinite(point.target_y))
        return false;
    values >> std::ws;
    return values.eof() || values.peek() == '#';
}

std::vector<ControlPoint> read_control_points(std::istream &file)
{
    std::vector<ControlPoint> points;
    std::string record;
    int line = 0;
    while (points.size() < maximum_control_points && std::getline(file, record)) {
        ++line;
        const std::string::size_type first = record.find_first_not_of(" \t\r");
        if (first == std::string::npos || record[first] == '#')
            continue;

        ControlPoint point;
        if (!parse_control_point(record, point))
            throw std::runtime_error("Could not read control-point coordinates on line " +
                                     std::to_string(line));
        points.push_back(point);
    }
    if (file.bad())
        throw std::runtime_error("Could not read the control-point file");
    return points;
}
