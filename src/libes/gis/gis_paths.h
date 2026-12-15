#ifndef GRASS_GIS_PATHS_H
#define GRASS_GIS_PATHS_H

#include <cstdio>
#include <string>

std::string gis_location_path();
std::string gis_file_path(const char *element, const char *name, const char *mapset);
bool gis_path_exists(const char *path);
const char *gis_mapset_separator(const char *name);
std::FILE *gis_open_mapset_file(const char *element, const char *name,
                               const char *mapset, const char *mode = "r");
std::FILE *gis_create_mapset_file(const char *element, const char *name,
                                 const char *mode = "w");

#endif
