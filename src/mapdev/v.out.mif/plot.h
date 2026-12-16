#ifndef GRASS_VECTOR_MAPINFO_PLOT_H
#define GRASS_VECTOR_MAPINFO_PLOT_H

#include "gis.h"

void export_mapinfo(char *name, char *mapset, const char *prefix,
                    struct Colors *colors, struct Categories *labels);

#endif
