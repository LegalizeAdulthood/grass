/* %W% %G% */
/*
**  Written by R.L.Glenn 2/26/90
**  USDA, Soil COnservation Service, CGIS Division
*/
#include <cmath>
#include <cstdio>

#include "gis.h"
#include "scs_gef.h"

#define LINE1_FMT "%-30.30s%-8ld%-7.7s%-24.24s\n"
#define LINE2_FMT "%-30.30s%-15.15s%-18.18s%-9.9s\n"
#define LINE3_FMT "%2s %12.3f %12.3f %9s%5d%3d%3d  %8s%5d%3d%3d\n"

namespace {

struct Dms {
    int degrees;
    int minutes;
    int seconds;
};

/* Convert latitude or longitude to degrees, minutes, and seconds. */
Dms degrees_minutes_seconds(double coordinate)
{
    const int seconds = static_cast<int>(std::abs(coordinate) * 3600.0);
    return {seconds / 3600, (seconds / 60) % 60, seconds % 60};
}

}

void write_gef_head(const struct Map_info &map, const GefHeader &header,
                    struct Key_Value *keys, ScsExportProjection &projection, FILE *output)
{
    const int code = G_projection();
    const char *coordinate_system = "Inches";
    char name[32] = "Table";
    if (code == PROJECTION_LL) {
        std::snprintf(name, sizeof(name), "Lat/Lon");
        coordinate_system = "Degrees";
    }
    else if (keys) {
        /* Get input projection parameters. */
        const char *proj = G_find_key_value("proj", keys);
        std::snprintf(name, sizeof(name), "%.12s%4d", proj ? proj : "", header.zone);
        coordinate_system = G_database_unit_name(0);
    }

    fprintf(output, LINE1_FMT, header.map_name, header.orig_scale, name, header.area_name);
    fprintf(output, LINE2_FMT, header.organization, header.source_date, header.data_type,
            coordinate_system);

    /* Go through the lines for the enclosing bounds, then expand them by 5%. */
    double north = map.head.N, south = map.head.S;
    double east = map.head.E, west = map.head.W;
    if (map.n_lines > 0) {
        north = map.Line[1].N;
        south = map.Line[1].S;
        east = map.Line[1].E;
        west = map.Line[1].W;
        for (int i = 2; i <= map.n_lines; ++i) {
            const P_LINE &line = map.Line[i];
            if (line.type == DEAD_LINE || line.type == DEAD_AREA || line.type == DEAD_DOT)
                continue;
            if (line.N > north)
                north = line.N;
            if (line.S < south)
                south = line.S;
            if (line.E > east)
                east = line.E;
            if (line.W < west)
                west = line.W;
        }
    }
    const double dx = (east - west) * 0.05, dy = (north - south) * 0.05;
    const ScsCoordinate corners[4] = {{west - dx, south - dy}, {west - dx, north + dy},
                                      {east + dx, north + dy}, {east + dx, south - dy}};
    const char *names[4] = {"SW", "NW", "NE", "SE"};
    for (int i = 0; i < 4; ++i) {
        const ScsCoordinate geographic = code == PROJECTION_XY ? ScsCoordinate{0.0, 0.0}
            : projection.geographic(corners[i].x, corners[i].y);
        const Dms lon = degrees_minutes_seconds(geographic.x);
        const Dms lat = degrees_minutes_seconds(geographic.y);
        fprintf(output, LINE3_FMT, names[i], geographic.x, geographic.y,
                "LONGITUDE", lon.degrees, lon.minutes, lon.seconds,
                "LATITUDE", lat.degrees, lat.minutes, lat.seconds);
    }
}
