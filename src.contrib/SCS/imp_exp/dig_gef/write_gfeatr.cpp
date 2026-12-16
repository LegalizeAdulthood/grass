/* %W% %G% */
/*
**  Written by R.L.Glenn  2/26/90
**  USDA, Soil Conservation Service, CGIS Division
*/
#include "gis.h"
#include "scs_gef.h"

#define LINE_FMT "%7s%-9.9s%-9.9s%5d%5d%5d\n"

void write_gef_featrs(struct Map_info &map, struct line_pnts *points,
                      struct Categories *cats, ScsExportProjection &projection, FILE *output)
{
    fprintf(output, "-text\n");

    for (int i = 1; i <= map.n_lines; ++i) {
        const P_LINE &line = map.Line[i];
        /* Skip area lines. */
        if (line.type != LINE)
            continue;
        if (Vect_internal_Read_line(&map, points, line.offset) < 0)
            G_fatal_error("Unable to read vector line %d", i);

        const std::string label = gef_label(cats, line.att > 0 ? map.Att[line.att].cat : 0);
        fprintf(output, LINE_FMT, "9000435", label.c_str(), "", 0, 0, points->n_points);
        write_gef_coordinates(points, projection, output);
    }
}
