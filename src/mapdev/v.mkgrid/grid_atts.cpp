/*
 * Added June 2000, DD Gray, to provide optional automatic area points
 * and attributes for the grid.
 */
#include <algorithm>
#include <string>

#include "dig_atts.h"
#include "grid_structs.h"

static std::string row_name(int row)
{
    std::string name;
    do {
        name += static_cast<char>('A' + row % 26);
        row = row / 26 - 1;
    } while (row >= 0);
    std::reverse(name.begin(), name.end());
    return name;
}

void write_grid_attributes(char *name, const GridDescription &grid, const GridTransform &transform,
                           GridAttributes attributes, CELL value)
{
    FILE *file = G_fopen_new("dig_att", name);
    if (!file)
        G_fatal_error("Unable to create attributes for grid <%s>", name);

    Categories labels = {};
    char title[] = "";
    G_init_cats(attributes == GridAttributes::constant ? 0 : grid.rows * grid.columns,
                title, &labels);

    /* Create label points at cell centers and assign categories by row or column. */
    for (int row = 0; row < grid.rows; ++row) {
        const int from_north = grid.rows - row - 1;
        for (int column = 0; column < grid.columns; ++column) {
            const GridPoint center = transform.point(column + 0.5, row + 0.5);
            CELL category = value;
            if (attributes != GridAttributes::constant) {
                category = attributes == GridAttributes::columns
                    ? column * grid.rows + from_north + 1
                    : from_north * grid.columns + column + 1;
                std::string label = row_name(from_north) + " " + std::to_string(column + 1);
                G_set_cat(category, label.data(), &labels);
            }

            if (write_att(file, 'A', center.x, center.y, category) < 0) {
                fclose(file);
                G_fatal_error("Unable to write attributes for grid <%s>", name);
            }
        }
    }

    if (fclose(file) != 0)
        G_fatal_error("Unable to finish attributes for grid <%s>", name);
    const int result = G_write_vector_cats(name, &labels);
    G_free_cats(&labels);
    if (result < 0)
        G_fatal_error("Unable to write category labels for grid <%s>", name);
}
