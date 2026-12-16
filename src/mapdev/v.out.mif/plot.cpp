/*
 * $Id$
 *
 * plot() - vector reading
 */

#include "plot.h"
#include "Vect.h"

#include <cstring>
#include <map>
#include <string>
#include <vector>

static void write_header(FILE *mif)
{
    fprintf(mif, "Version 300\n");
    fprintf(mif, "Charset \"WindowsLatin1\"\n");
    fprintf(mif, "Delimiter \"|\"\n");
    fprintf(mif, "CoordSys Earth Projection 20, 109, \"m\", \n");
    fprintf(mif, "5.387638889, 52.156160556, 0.9999079, 155000, 463000\n");
    fprintf(mif, "Bounds (-99845000, -99537000)(100155000, 100463000)\n");
    fprintf(mif, "Columns 2\n");
    fprintf(mif, "id integer\n");
    fprintf(mif, "category char(128)\n");
    fprintf(mif, "Data\n\n");
}

static void write_category(FILE *mid, CELL category, struct Categories *labels)
{
    const char *label = labels ? G_get_cat(category, labels) : "";
    fprintf(mid, "%d|", static_cast<int>(category));
    if (strpbrk(label, "|\"\r\n")) {
        fputc('"', mid);
        for (; *label; ++label) {
            if (*label == '"')
                fputc('"', mid);
            fputc(*label == '\r' || *label == '\n' ? ' ' : *label, mid);
        }
        fputc('"', mid);
    }
    else
        fputs(label, mid);
    fputc('\n', mid);
}

static void write_brush(FILE *mif, struct Colors &colors, CELL category)
{
    int r = 0, g = 0, b = 0;
    G_get_color(category, &r, &g, &b, &colors);
    const int color = r * 65536 + 256 * g + b;
    fprintf(mif, "Brush(2, %d , %d)\n", color, color);
}

static void write_vertices(FILE *mif, const struct line_pnts &points)
{
    fprintf(mif, "%d\n", points.n_points);
    for (int i = 0; i < points.n_points; ++i)
        fprintf(mif, "%10.1f %10.1f\n", points.x[i], points.y[i]);
}

static void write_areas(FILE *mif, FILE *mid, struct Map_info &map,
                        struct line_pnts *points, struct Colors *colors,
                        struct Categories *labels)
{
    /* Store the category and index of each valid area, sorted by category. */
    std::map<CELL, std::vector<int>> areas;
    for (int i = 1; i <= map.n_areas; ++i)
        if (AREA_ALIVE(&map.Area[i]))
            areas[V2_area_att(&map, i)].push_back(i);

    /* Write one region per category, counting each island as a ring. */
    for (const std::pair<const CELL, std::vector<int>> &entry : areas) {
        size_t count = entry.second.size();
        for (const int index : entry.second)
            count += map.Area[index].n_isles;

        fprintf(mif, "Region %zu\n", count);
        write_category(mid, entry.first, labels);
        for (const int index : entry.second) {
            if (Vect_get_area_points(&map, index, points) < 0)
                G_fatal_error("Cannot read vector area %d", index);
            write_vertices(mif, *points);
            for (int i = 0; i < map.Area[index].n_isles; ++i) {
                const int isle = map.Area[index].isles[i];
                if (Vect_get_isle_points(&map, isle, points) < 0)
                    G_fatal_error("Cannot read vector island %d", isle);
                write_vertices(mif, *points);
            }
        }
        if (colors)
            write_brush(mif, *colors, entry.first);
    }
}

static void write_points_and_lines(FILE *mif, FILE *mid, struct Map_info &map,
                                  struct line_pnts *points, struct Categories *labels)
{
    for (int index = 1; index <= V2_num_lines(&map); ++index) {
        const int kind = V2_read_line(&map, points, index);
        if (kind == DOT && points->n_points > 0) {
            fprintf(mif, "Point %10.1f %10.1f\n", points->x[0], points->y[0]);
        }
        else if (kind == LINE && points->n_points >= 2) {
            fputs("Pline ", mif);
            write_vertices(mif, *points);
        }
        else {
            continue;
        }

        write_category(mid, V2_line_att(&map, index), labels);
    }
}

void export_mapinfo(char *name, char *mapset, const char *prefix,
                    struct Colors *colors, struct Categories *labels)
{
    struct Map_info map;
    if (Vect_open_old(&map, name, mapset) < 2)
        G_fatal_error("Vector file <%s> needs topology. Run v.support first.", name);

    const std::string mif_name = std::string(prefix) + ".mif";
    const std::string mid_name = std::string(prefix) + ".mid";
    /* Output is written to the supplied paths, outside the GRASS mapset. */
    FILE *mif = fopen(mif_name.c_str(), "w");
    if (!mif)
        G_fatal_error("Cannot open output file <%s>", mif_name.c_str());
    FILE *mid = fopen(mid_name.c_str(), "w");
    if (!mid)
        G_fatal_error("Cannot open output file <%s>", mid_name.c_str());

    struct line_pnts *points = Vect_new_line_struct();
    write_header(mif);
    write_areas(mif, mid, map, points, colors, labels);
    write_points_and_lines(mif, mid, map, points, labels);

    const bool geometry_ok = fclose(mif) == 0;
    const bool attributes_ok = fclose(mid) == 0;
    Vect_destroy_line_struct(points);
    Vect_close(&map);
    if (!geometry_ok || !attributes_ok)
        G_fatal_error("Cannot finish MapInfo export <%s>", prefix);
}
