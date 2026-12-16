/* %W% %G% */
/*
**  Written by R.L.Glenn  2/26/90
**  USDA, Soil Conservation Service, CGIS Division
*/
#include <cstdlib>

#include "gis.h"
#include "scs_gef.h"

#define LINE_FMT "%7s%-9.9s%-9.9s%5d%5d%5d\n"
#define COOR_FMT "                %12.7f%12.7f\n"

namespace {

/* Resolve a boundary's area on either side, including an isle's owner. */
int owning_area(const struct Map_info &map, int side)
{
    return side < 0 ? map.Isle[-side].area : side;
}

int area_category(const struct Map_info &map, int area)
{
    return area > 0 && map.Area[area].att > 0 ? map.Att[map.Area[area].att].cat : 0;
}

}

std::string gef_label(struct Categories *cats, int category)
{
    const std::string label = G_get_cat(category, cats);
    const std::string::size_type begin = label.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos)
        return std::to_string(category);
    return label.substr(begin, label.find_first_of(" \t\r\n", begin) - begin);
}

void write_gef_coordinates(const struct line_pnts *points,
                           ScsExportProjection &projection, FILE *output)
{
    for (int i = 0; i < points->n_points; ++i) {
        const ScsCoordinate point = projection.geographic(points->x[i], points->y[i]);
        fprintf(output, COOR_FMT, point.x, point.y);
    }
}

void write_gef_lines(struct Map_info &map, struct line_pnts *points,
                     struct Categories *cats, ScsExportProjection &projection, FILE *output)
{
    fprintf(output, "-head\n");

    for (int i = 1; i <= map.n_lines; ++i) {
        const P_LINE &line = map.Line[i];
        /* Skip anything other than area lines. */
        if (line.type != AREA)
            continue;

        /* Get the category for the areas to the left and right. */
        const int left = owning_area(map, line.left);
        const int right = owning_area(map, line.right);
        const int left_cat = area_category(map, left);
        const int right_cat = area_category(map, right);
        const std::string left_label = left_cat ? gef_label(cats, left_cat) : "";
        const std::string right_label = right_cat ? gef_label(cats, right_cat) : "";

        if (Vect_internal_Read_line(&map, points, line.offset) < 0)
            G_fatal_error("Unable to read vector boundary %d", i);
        fprintf(output, LINE_FMT, "9000230", left_label.c_str(), right_label.c_str(),
                left_cat ? left : 0, right_cat ? right : 0, points->n_points);
        write_gef_coordinates(points, projection, output);
    }
}
