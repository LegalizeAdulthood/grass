/* %W% %G% */
/*
**  Written by R.L.Glenn  2/26/90
**  USDA, Soil Conservation Service, CGIS Division
*/
#include "gis.h"
#include "scs_gef.h"

#define LINE_FMT "%7s%-9.9s%12.7f%12.7f\n"

void write_gef_points(struct Map_info &map, struct line_pnts *points,
                      struct Categories *cats, ScsExportProjection &projection, FILE *output)
{
    fprintf(output, "-line\n");

    /* Cycle through the areas and export their attribute points. */
    for (int i = 1; i <= map.n_areas; ++i) {
        const int attribute = map.Area[i].att;
        if (attribute <= 0 || map.Att[attribute].cat <= 0)
            continue;

        const P_ATT &area = map.Att[attribute];
        const std::string label = gef_label(cats, area.cat);
        const ScsCoordinate point = projection.geographic(area.x, area.y);
        fprintf(output, LINE_FMT, "9000330", label.c_str(), point.x, point.y);
    }

    /* Cycle through the lines. Only DOTs represent GEF symbols. */
    for (int i = 1; i <= map.n_lines; ++i) {
        const P_LINE &line = map.Line[i];
        if (line.type != DOT)
            continue;
        if (Vect_internal_Read_line(&map, points, line.offset) < 0 || points->n_points == 0)
            G_fatal_error("Unable to read vector symbol %d", i);

        const std::string label = gef_label(cats, line.att > 0 ? map.Att[line.att].cat : 0);
        const ScsCoordinate point = projection.geographic(points->x[0], points->y[0]);
        fprintf(output, LINE_FMT, "9000439", label.c_str(), point.x, point.y);
    }
}
