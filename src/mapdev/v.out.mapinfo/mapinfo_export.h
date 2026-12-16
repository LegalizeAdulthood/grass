#pragma once

#include "Vect.h"

enum class MapInfoFeature { site, point, line, area };

void write_mapinfo_label(FILE *output, int category, const char *label, bool categories);
void write_mapinfo_vertices(FILE *output, int count, const double *east, const double *north);
void write_mapinfo_sites(FILE *sites, FILE *mif, FILE *mid);
void write_mapinfo_areas(struct Map_info &map, struct Categories &labels, FILE *mif, FILE *mid);
void write_mapinfo_lines(struct Map_info &map, struct Categories &labels, FILE *mif, FILE *mid,
                         MapInfoFeature feature, bool edges);
