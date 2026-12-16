#ifndef GRASS_R_INFO_REPORT_H
#define GRASS_R_INFO_REPORT_H

#include <cstdio>

int write_raster_report(FILE *out, char *name, char *mapset, bool range_only,
                        bool resolution_only, bool type_only);

#endif
