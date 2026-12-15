#ifndef GRASS_RASTER_METADATA_H
#define GRASS_RASTER_METADATA_H

#include <string>
#include "gis.h"

std::string gis_find_raster_mapset(char *name, char *mapset);
RASTER_MAP_TYPE gis_raster_map_type(const char *name, const char *mapset);

inline std::string gis_raster_misc(const char *name)
{
    return std::string("cell_misc/") + name;
}

// Check the qualifier before G_find_cell can strip it from the name.
bool gis_raster_mapset_matches(const char *name, const char *mapset);
std::string gis_raster_name(const char *name, const char *mapset);

#endif
