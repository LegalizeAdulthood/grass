/*
*  THIS FUNCTION CONVERTS GRASS AREA DATA INTO MAPINFO IMPORT FORMAT
*
* $Id$
*
*  Written BY:
*  R.L. Glenn, USDA, NRCS, 9/19/95
*/

#include <memory>
#include <string>
#include <vector>

#include "gis.h"
#include "mapinfo_export.h"

int prune_points(double x[], double y[], int *count, double tolerance);

void write_mapinfo_areas(struct Map_info &map, struct Categories &labels, FILE *mif, FILE *mid)
{
    const int maximum_islands = 2000; /* Maximum islands per MapInfo feature. */
    const double tolerance = 0.00001; /* Eliminate duplicate coordinate records. */
    using Points = std::unique_ptr<struct line_pnts, decltype(&Vect_destroy_line_struct)>;

    /* Process the areas sequentially. */
    for (int index = 1; index <= V2_num_areas(&map); ++index) {
        const P_AREA &area = map.Area[index];
        if (!AREA_ALIVE(&area))
            continue;
        const int category = V2_area_att(&map, index);
        if (category == 0)
            G_fatal_error("Area %d has no category value", index);
        if (area.n_isles > maximum_islands)
            G_fatal_error("Area %d exceeds the MapInfo maximum of %d islands", index, maximum_islands);

        std::vector<Points> rings;
        Points outline(Vect_new_line_struct(), Vect_destroy_line_struct);
        if (Vect_get_area_points(&map, index, outline.get()) < 0)
            G_fatal_error("Unable to read vector area %d", index);
        if (outline->n_points > 0)
            prune_points(outline->x, outline->y, &outline->n_points, tolerance);
        if (outline->n_points < 4) {
            G_warning("Area %d is too small for MapInfo export", index);
            continue;
        }
        rings.push_back(std::move(outline));

        /* Read islands before writing the region so its ring count stays exact. */
        for (int i = 0; i < area.n_isles; ++i) {
            const int island = area.isles[i];
            Points ring(Vect_new_line_struct(), Vect_destroy_line_struct);
            if (Vect_get_isle_points(&map, island, ring.get()) < 0)
                G_fatal_error("Unable to read vector island %d", island);
            if (ring->n_points > 0)
                prune_points(ring->x, ring->y, &ring->n_points, tolerance);
            if (ring->n_points >= 4)
                rings.push_back(std::move(ring));
            else
                G_warning("Island %d of area %d is too small for MapInfo export", island, index);
        }

        fprintf(mif, "Region %zu\n", rings.size());
        for (const Points &ring : rings) {
            fprintf(mif, " %d\n", ring->n_points);
            write_mapinfo_vertices(mif, ring->n_points, ring->x, ring->y);
        }
        fputs("    Pen (1,2,0)\n", mif);

        /* Eliminate everything after the first tilde in the area label. */
        std::string label = G_get_cat(category, &labels);
        const size_t separator = label.find('~');
        if (separator != std::string::npos)
            label.resize(separator);
        write_mapinfo_label(mid, category, label.c_str(), true);
    }
}
