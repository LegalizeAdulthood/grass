/*
*
*  THIS FUNCTION WRITES THE MAPINFO IMPORT COORDINATE RECORDS
*  FOR A POINT, LINE, POLYGON.
*
*  WRITTEN for MOSS BY:
*  CHRIS EMMERICH, AUTOMETRIC INC., 10/3/89
*  Modified BY:
*  R.L. Glenn, USDA, NRCS, 9/19/95
*/

#include "gis.h"
#include "mapinfo_export.h"

void write_mapinfo_vertices(FILE *output, int count, const double *east, const double *north)
{
    /* Write the coordinate records. */
    for (int i = 0; i < count; ++i)
        fprintf(output, "%.5f %.5f\n", east[i], north[i]);
}

void write_mapinfo_label(FILE *output, int category, const char *label, bool categories)
{
    if (categories)
        fprintf(output, "%d,", category);
    /* Label Char(20) is the declared width in the MIF header. */
    fputc('"', output);
    for (int i = 0; i < 20 && label[i]; ++i) {
        if (label[i] == '"')
            fputc('"', output);
        fputc(label[i] == '\r' || label[i] == '\n' ? ' ' : label[i], output);
    }
    fputs("\"\n", output);
}

void write_mapinfo_lines(struct Map_info &map, struct Categories &labels, FILE *mif, FILE *mid,
                         MapInfoFeature feature, bool edges)
{
    struct line_pnts *points = Vect_new_line_struct();
    /* Process points, lines, or area edges with line attributes. */
    for (int line = 1; line <= V2_num_lines(&map); ++line) {
        const int type = V2_read_line(&map, points, line);
        if (type < 0)
            G_fatal_error("Unable to read vector feature %d", line);

        const int category = V2_line_att(&map, line);
        if (feature == MapInfoFeature::point && type == DOT && points->n_points > 0) {
            fputs("Point ", mif);
            write_mapinfo_vertices(mif, 1, points->x, points->y);
            fputs("    Symbol (49,0,12)\n", mif);
        }
        else if (feature == MapInfoFeature::line &&
                 (type == LINE || (type == AREA && (edges || category > 0))) &&
                 points->n_points >= 2) {
            fprintf(mif, "Pline %d\n", points->n_points);
            write_mapinfo_vertices(mif, points->n_points, points->x, points->y);
            fputs("    Pen (1,2,0)\n", mif);
        }
        else
            continue;

        write_mapinfo_label(mid, category, category ? G_get_cat(category, &labels) : "", true);
    }
    Vect_destroy_line_struct(points);
}
