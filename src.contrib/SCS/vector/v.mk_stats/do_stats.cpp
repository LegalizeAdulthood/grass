/* %W% %G% */
/* do_dot.c    1.0   4/01/91
*
*     Purpose
*        Extract area and label info from the digit file
*		by cat number.
*	    The out put contains cat:total area:list (area_num  area ...)
*/

#include <utility>
#include <vector>

#include "gis.h"
#include "Vect.h"
#include "V_.h"
#include "local_proto.h"

int do_stats(char *input, int names, int verbose, int output)
{
    char *mapset = G_find_vector(input, "");
    struct Map_info map{};
    if (!mapset || Vect_open_old(&map, input, mapset) < 2)
        G_fatal_error("Run v.support to build topology for %s", input);

    struct Categories labels{};
    const bool have_labels = names && G_read_vector_cats(input, mapset, &labels) >= 0;
    FILE *statistics = nullptr;
    if (output)
    {
        statistics = G_fopen_new("dig_stats", input);
        if (!statistics)
            G_fatal_error("Cannot create vector statistics for %s", input);
    }

    /* Group areas by category and record both totals and feature areas. */
    std::vector<std::pair<int, double>> areas;
    const int categories = have_labels ? labels.num : map.n_atts;
    for (int category = 0; category <= categories; category++)
    {
        areas.clear();
        double total = 0;
        for (int area = 1; area <= map.n_areas; area++)
        {
            const int attribute = map.Area[area].att;
            if (attribute <= 0 || map.Att[attribute].cat != category)
                continue;
            P_AREA *polygon = nullptr;
            if (V2_get_area(&map, area, &polygon) != 0)
                G_fatal_error("Cannot read vector area %d", area);
            double value = 0;
            dig_find_area2(&map, polygon, &value);
            areas.emplace_back(area, value);
            total += value;
        }
        if (total <= 0)
            continue;
        if (statistics)
        {
            fprintf(statistics, "%d:%.3f:", category, total);
            for (const std::pair<int, double> &area : areas)
                fprintf(statistics, " %d %.3f", area.first, area.second);
            fputc('\n', statistics);
        }
        if (verbose)
        {
            const char *label = have_labels ? G_get_cat(category, &labels) : "";
            fprintf(stderr, "cat %d label %s total_area %f areas are:", category, label, total);
            for (const std::pair<int, double> &area : areas)
                fprintf(stderr, "%d,", area.first);
            fputc('\n', stderr);
        }
    }

    if (have_labels)
        G_free_cats(&labels);
    Vect_close(&map);
    return statistics ? fclose(statistics) : 0;
}
