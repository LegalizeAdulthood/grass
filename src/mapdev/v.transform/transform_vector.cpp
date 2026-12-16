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
*  Written by the Radim Blazek
*/

#include <cmath>
#include <filesystem>
#include <memory>
#include <stdexcept>

#include "gis.h"
#include "libtrans.h"
#include "transform_vector.h"
#include "vector_coordinate_output.h"

static dig_head transformed_header(dig_head &source, const std::string &name)
{
    /* Copy the source header and update metadata for the transformed map. */
    dig_head header = {};
    Vect_copy_head_data(&source, &header);

    char month[4];
    int day, year;
    if (sscanf(G_date(), "%*s%3s%d%*s%d", month, &day, &year) == 3)
        snprintf(header.date, sizeof(header.date), "%s %d %d", month, day, year);

    G_strncpy(header.your_name, G_whoami(), sizeof(header.your_name) - 1);
    const std::string title = "transformed from " + name;
    G_strncpy(header.map_name, title.c_str(), sizeof(header.map_name) - 1);
    header.orig_scale = 0;
    header.plani_zone = 0;
    header.map_thresh = 0.0;
    return header;
}

void apply_control_point_transform(std::string &source, std::string &mapset,
                                   const std::string &output)
{
    Vect_set_open_level(1);
    Map_info map = {};
    if (Vect_open_old(&map, source.data(), mapset.data()) < 1)
        throw std::runtime_error("Unable to open input vector <" + source + ">");
    std::unique_ptr<Map_info, decltype(&Vect_close)> input_vector(&map, Vect_close);

    const VectorCoordinates transform = [](double &x, double &y) {
        return transform_a_into_b(x, y, &x, &y) == 0 && std::isfinite(x) && std::isfinite(y);
    };
    const std::filesystem::path source_mapset = std::filesystem::path(G_location_path()) / mapset;
    VectorCoordinateOutput stage(output);
    stage.prepare(map, source_mapset, source, transformed_header(map.head, source), transform);
    input_vector.reset();
    stage.publish();
}
