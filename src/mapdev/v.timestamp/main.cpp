/* based on r.timestamp by Michael Shapiro
 *
 *      Copyright (C) 2000 by the GRASS Development Team
 *      Author:  Markus Neteler <neteler@geog.uni-hannover.de>
 *               Institute of Physical Geography and Landscape Ecology
 *               University of Hannover, Germany
 *
 *      This program is free software under the GPL (>=v2)
 *      Read the file COPYING coming with GRASS for details.
 */

#include <cstdio>
#include <cstring>
#include <string>

#include "gis.h"
#include "Vect.h"

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description =
        "Print, set, or clear a timestamp for a vector map.";

    Option *map = G_define_option();
    map->key = "map";
    map->type = TYPE_STRING;
    map->gisprompt = "old,dig,vector";
    map->description = "Input vector map";

    Option *vect = G_define_option();
    vect->key = "vect";
    vect->type = TYPE_STRING;
    vect->description = "Input vector map (alias for map)";

    Option *date = G_define_option();
    date->key = "date";
    date->key_desc = "timestamp";
    date->type = TYPE_STRING;
    date->description = "datetime, datetime1/datetime2, or none";

    if (G_parser(argc, argv))
        return 1;
    if (static_cast<bool>(map->answer) == static_cast<bool>(vect->answer))
    {
        G_fatal_error("Specify one of map= or vect=");
        return 1;
    }

    // G_find_vector removes a mapset qualifier from the name it receives.
    std::string name = map->answer ? map->answer : vect->answer;
    char *mapset = G_find_vector(name.data(), G_mapset());
    if (!mapset || std::strcmp(mapset, G_mapset()) != 0)
    {
        G_fatal_error("Vector map must exist in the current mapset");
        return 1;
    }

    Map_info vector{};
    const int level = Vect_open_old(&vector, name.data(), mapset);
    if (level > 0)
        Vect_close(&vector);
    if (level < 2)
    {
        G_fatal_error(level > 0 ? "Run v.support on the vector map first"
                               : "Unable to open the vector map");
        return 1;
    }

    TimeStamp stamp{};
    if (!date->answer)
    {
        if (G_read_vector_timestamp(name.data(), mapset, &stamp) != 1)
            return 1;
        return G_write_timestamp_stream(stdout, &stamp) < 0 ? 1 : 0;
    }
    if (std::strcmp(date->answer, "none") == 0)
        return G_remove_vector_timestamp(name.data()) < 0 ? 1 : 0;
    if (G_scan_timestamp(&stamp, date->answer) != 1)
    {
        G_fatal_error("Invalid timestamp");
        return 1;
    }
    return G_write_vector_timestamp(name.data(), &stamp) < 0 ? 1 : 0;
}
