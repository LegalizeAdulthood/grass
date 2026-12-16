/* %W% %G% */
/*
**  Written by Dave Gerdes  6/89
**  US Army Construction Engineering Research Lab
*/
#include <cstdio>
#include <cstring>
#include <string>

#include "gis.h"
#include "dlg_export_layout.h"
#include "export_projection.h"
#include "scs_dlg.h"

#define LINE1_FMT  "%-30.30s %-20.20s %-20.20s\n"
#define LINE2_FMT  "%-40.40s %-10.10s%c%8ld            \n"
#define LINE3_FMT  "Produced by GRASS v.export-DLG                                          \n"
#define LINE4_FMT  "%6d%6d%6d%6d%-18s%6d%6d%6d%6d      \n"
#define LINE5_FMT  "%-24s%-24s%-24s\n"
#define LINE10_FMT "%18s%18s%18s%18s\n"
#define LINE11_FMT "%2s    %12.6lf%12.6lf      %12.2lf%12.2lf            \n"
#define LINE15_FMT "%20s%4d%6d%6d %c%c %6d%6d %c%c%c%6d%6d   %c\n"

#define DLG3_CODE       3
#define NUM_TRANSFORMS  4
#define NUM_SIDES       4
#define NUM_CATS        1
#define DIG_UNITS       0.001

namespace {

/* uses a circular buffer of 200 bytes */
char *dtype(double value, int width, int decimals)
{
    static char buffer[200];
    static char *next = buffer;
    char format[32];

    if (buffer + sizeof(buffer) - next < width + decimals + 12)
        next = buffer;
    std::snprintf(format, sizeof(format), "%%%d.%de", width, decimals);
    std::sprintf(next, format, value);
    *std::strchr(next, 'e') = 'D';
    char *result = next;
    next += std::strlen(next) + 1;
    return result;
}

int projection_code(int projection, struct Key_Value *keys)
{
    if (!keys)
        return projection;

    const char *name = G_find_key_value("name", keys);
    if (name && std::strncmp(name, "State", 5) == 0)
        return 2;
    const char *proj = G_find_key_value("proj", keys);
    if (!proj)
        return PROJECTION_OTHER;
    if (std::strcmp(proj, "utm") == 0)
        return 1;
    if (std::strcmp(proj, "aea") == 0)
        return 3;
    if (std::strcmp(proj, "lcc") == 0)
        return 5;
    if (std::strcmp(proj, "merc") == 0)
        return 6;
    if (std::strcmp(proj, "tmerc") == 0)
        return 7;
    return PROJECTION_OTHER;
}

}

void write_scs_dlg_head(struct Map_info *map, FILE *fp)
{
    const struct dig_head &header = map->head;
    const int projection = G_projection();
    const bool projected = projection != PROJECTION_XY && projection != PROJECTION_LL;
    struct Key_Value *keys = projected ? G_get_projinfo() : nullptr;
    if (projected && !keys)
        G_fatal_error("Unable to read PROJ_INFO for the current location");

    fprintf(fp, LINE1_FMT, header.organization, header.source_date, header.your_name);
    fprintf(fp, LINE2_FMT, header.map_name, header.date, ' ',
            projected ? header.orig_scale : 1L);

    /* Read the values and create line 3 projection information. */
    std::string description = header.line_3;
    if (keys) {
        description.clear();
        for (int i = 1; i < keys->nitems; ++i)
            description += std::string(keys->key[i]) + "=" + keys->value[i] + " ";
        if (description.size() > 72)
            description = keys->value[0];
    }
    fprintf(fp, "%-72.72s\n", description.c_str());

    int units = projection == PROJECTION_LL ? DEGREES : 0;
    double resolution = 1.0;
    if (projected) {
        /* USGS specifies 2 for meters, where GRASS uses 1. */
        const char *unit = G_database_unit_name(0);
        units = unit && (*unit == 'f' || *unit == 'F') ? 1 : 2;
        double meters = G_database_units_to_meters_factor();
        if (meters == 0.0)
            meters = units == 1 ? 0.3048 : 1.0;
        resolution = header.orig_scale * meters * DIG_UNITS;
    }
    fprintf(fp, LINE4_FMT,
            DLG3_CODE,                        /* DLG-3 format */
            projection_code(projection, keys),
            header.plani_zone,                /* zone */
            units,
            dtype(resolution, 18, 11),
            NUM_TRANSFORMS,                   /* transformation parameters */
            0,                                /* accuracy and miscellaneous records */
            NUM_SIDES,                        /* sides to window polygon */
            NUM_CATS);                        /* DLG categories */

    for (int i = 5; i <= 9; ++i)
        fprintf(fp, LINE5_FMT, dtype(0.0, 14, 15), dtype(0.0, 14, 15),
                dtype(0.0, 14, 15));
    fprintf(fp, LINE10_FMT, dtype(1.0, 18, 11), dtype(0.0, 18, 11),
            dtype(0.0, 18, 11), dtype(0.0, 18, 11));

    const P_AREA &bounds = map->Area[1];
    const ScsCoordinate grid[4] = {{bounds.W, bounds.S}, {bounds.W, bounds.N},
                                   {bounds.E, bounds.N}, {bounds.E, bounds.S}};
    ScsCoordinate geographic[4] = {grid[0], grid[1], grid[2], grid[3]};
    /* Compute latitude and longitude for each corner. */
    if (keys) {
        ScsExportProjection transform(keys);
        for (ScsCoordinate &corner : geographic)
            corner = transform.geographic(corner.x, corner.y);
        G_free_key_value(keys);
    }
    const char *names[4] = {"SW", "NW", "NE", "SE"};
    for (int i = 0; i < 4; ++i)
        fprintf(fp, LINE11_FMT, names[i], geographic[i].y, geographic[i].x,
                grid[i].x, grid[i].y);

    fprintf(fp, LINE15_FMT,
            "",                 /* category name */
            0,                  /* default formatting for major/minor pairs */
            map->n_nodes,       /* nodes */
            map->n_nodes,
            '0',                /* node-area links */
            '1',                /* node-line links */
            map->n_areas,       /* areas */
            map->n_areas,
            '0',                /* area-node links */
            '1',                /* area-line links */
            '0',                /* area-coordinate lists */
            map->n_lines,       /* lines */
            map->n_lines,
            '1');               /* line-coordinate lists */
}
