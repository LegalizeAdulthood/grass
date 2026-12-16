#include <algorithm>
#include <limits>
#include <memory>
#include <sstream>
#include <string>

#include "gis.h"
#include "dig_atts.h"
#include "reproject.h"

bool reproject_vector_features(Map_info &source, Map_info &destination,
                               VectorProjection &from, VectorProjection &to,
                               const char *name)
{
    /* Read and write the header information. */
    Vect_copy_head_data(&source.head, &destination.head);
    destination.head.plani_zone = to.zone();
    G_strncpy(destination.head.your_name, name, sizeof(destination.head.your_name) - 1);
    char month[4];
    int day, year;
    if (sscanf(G_date(), "%*s%3s%d%*s%d", month, &day, &year) == 3)
        snprintf(destination.head.date, sizeof(destination.head.date), "%s %d %d",
                 month, day, year % 100);

    /* Derive the output bounds from the transformed geometry. */
    const double limit = std::numeric_limits<double>::infinity();
    double east = -limit, west = limit, north = -limit, south = limit;
    const std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> points(
        Vect_new_line_struct(), Vect_destroy_line_struct);

    /* Read and transform each live feature in its original order. */
    for (;;) {
        const int type = Vect_read_next_line(&source, points.get());
        if (type == -2)
            break;
        if (type <= 0)
            return false;
        if (type >= DEAD_LINE)
            continue;

        for (int index = 0; index < points->n_points; ++index) {
            double &x = points->x[index], &y = points->y[index];
            if (!from.project_to(to, x, y))
                return false;
            east = std::max(east, x);
            west = std::min(west, x);
            north = std::max(north, y);
            south = std::min(south, y);
        }
        if (Vect_write_line(&destination, type, points.get()) < 0)
            return false;
    }

    destination.head.E = east != -limit ? east : 0.0;
    destination.head.W = west != limit ? west : 0.0;
    destination.head.N = north != -limit ? north : 0.0;
    destination.head.S = south != limit ? south : 0.0;
    return true;
}

bool reproject_vector_attributes(std::istream &source, FILE *destination,
                                 VectorProjection &from, VectorProjection &to)
{
    /* Copy the live area, line, and point records with new coordinates. */
    std::string line;
    while (std::getline(source, line)) {
        if (line.empty() || (line[0] != 'A' && line[0] != 'L' && line[0] != 'P'))
            continue;

        attribute record = {};
        std::istringstream fields(line);
        if (!(fields >> record.type >> record.x >> record.y >> record.cat) ||
            !from.project_to(to, record.x, record.y) ||
            write_att_struct(destination, &record) < 0)
            return false;
    }
    return !source.bad() && !ferror(destination);
}
