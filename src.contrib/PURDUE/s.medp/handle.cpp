/*- handle.c --nasty data handling function.
 *
 * Assuming that you've recently read the man page, allow me to explain what
 * this function is trying to achieve.  The input and grid data has been read
 * and now we need to get it into a form suitable to polish. Consider first
 * the possibility that each node has either one or no site associated with
 * it.  After verifying that the grid is actually a grid (possibly rotated by
 * an arbitrary angle) and finding the nearest node for each site, we can
 * form a polish table. Visually,
 *
 *      0                      q
 *      -------------------------
 *    0 |#|#|#|#|#|#|#|#|#|#|#|#|         The polish table:
 *      |#|#|#|#|#|#|#|#|#|#|#|#|         y[k][el], k=0,...,p, el=0,...,q
 *      |#|#|#|@|#|@|#|@|@|@|#|#|
 *      |#|#|@|#|@|#|@|#|@|@|#|#|          # == EMPTY_CELL
 *      |#|@|#|@|#|@|#|@|#|@|#|#|          @ == some site
 *      |#|#|@|#|@|#|@|#|@|#|#|#|
 *      |#|@|@|#|@|#|@|@|@|@|#|#|
 *      |#|@|#|@|#|@|#|@|#|@|#|#|
 *      |#|@|#|#|@|#|@|@|@|#|#|#|
 *      |#|#|@|@|#|@|@|#|@|#|#|#|
 *      |#|#|@|#|@|#|@|#|@|#|#|#|
 *      |#|#|#|#|#|#|#|#|#|#|#|#|
 *      |#|#|#|#|#|#|#|#|#|#|#|#|
 *    p |#|#|#|#|#|#|#|#|#|#|#|#|
 *      -------------------------
 *
 *
 * Important here is the concept of an empty cell (denoted by #). The grid
 * has (p+1)*(q+1) nodes, but there are  2+1 rows and 1+1 columns that are
 * completely empty.  To make output easier to format, we must reduce p by 2
 * and q by 1. Once that is done, we can zero out the bottom and right fringe
 * (collector cells). Now, we should also make sure that any extra top and
 * left fringe areas are empty. Once this is done, we are ready to do the
 * polish.
 *
 *
 * This basically describes what this function is doing. It could probably be
 * done more efficiently, but...
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "gis.h"
#include "Vect.h"
#include "polish.h"
#include "local_proto.h"

/* Grid values use the last row and column for the median polish effects. */
#include <algorithm>
#include <array>
#include <vector>

struct GridValues
{
    std::vector<double> values;
    std::vector<double *> cells;
    std::vector<double **> rows;

    GridValues(int row_count, int column_count, int depth)
        : values(static_cast<size_t>(row_count) * column_count * depth, EMPTY_CELL),
          cells(static_cast<size_t>(row_count) * column_count), rows(row_count)
    {
        for (size_t cell = 0; cell < cells.size(); ++cell)
            cells[cell] = values.data() + cell * depth;
        for (int row = 0; row < row_count; ++row)
            rows[row] = cells.data() + row * column_count;
    }
};

int handle(Map_info *map, int count, int verbose, double threshold,
           int effects, int report, FILE *output)
{
    extern double *datax, *datay;
    extern char **desc;
    /* Vector topology starts at 1. The returned grid is indexed from 0. */
    const int node_count = map->n_nodes;
    std::vector<double> east(node_count), north(node_count);
    std::vector<std::array<double, 2>> effects_xy(2 * node_count);
    std::vector<double *> row_effects(node_count), column_effects(node_count);
    for (int i = 0; i < node_count; ++i) {
        row_effects[i] = effects_xy[i].data();
        column_effects[i] = effects_xy[node_count + i].data();
    }
    double overall[2];
    int rows, columns;
    if (examine_grid(map, &rows, &columns, east.data(), north.data(), verbose,
                     row_effects.data(), column_effects.data(), overall))
        G_fatal_error("Problems with vector map: expected a rectangular grid");

    /* Associate each site with its nearest node and count coincident sites. */
    std::vector<int> node_for_site(count), depth_for_site(count), used(node_count);
    int depth = 1;
    for (int site = 0; site < count; ++site) {
        int index = 0;
        double best = HUGE_VAL;
        for (int i = 0; i < node_count; ++i) {
            const double distance = hypot(datax[site] - east[i], datay[site] - north[i]);
            if (distance < best) {
                index = i;
                best = distance;
            }
        }
        node_for_site[site] = index;
        depth_for_site[site] = used[index]++;
        depth = std::max(depth, used[index]);
    }

    GridValues values(rows + 1, columns + 1, depth);
    GridValues previous(rows + 1, columns + 1, depth);
    GridValues original(rows + 1, columns + 1, depth);
    for (int site = 0; site < count; ++site) {
        const int index = node_for_site[site];
        const int row = index / columns;
        const int column = index % columns;
        const int level = depth_for_site[site];
        values.rows[row][column][level] = original.rows[row][column][level] = atof(desc[site]);
        /* Save georeferencing for residual output. */
        snprintf(desc[site], MEDIAN_SITE_LABEL, "|%d|%d|%d|%d|", index, row, column, level);
    }

    /* Start row, column and overall effect collectors at zero for used axes. */
    for (int row = 0; row < rows; ++row)
        for (int col = 0; col < columns; ++col)
            if (used[row * columns + col]) {
                values.rows[row][columns][0] = 0.0;
                values.rows[rows][col][0] = 0.0;
            }
    values.rows[rows][columns][0] = 0.0;
    if (verbose)
        fprintf(stderr, "%d x %d grid of nodes, %d sites\n", rows, columns, count);
    int passes;
    if (median_polish(values.rows.data(), previous.rows.data(), &passes,
                      rows, columns, depth, threshold, verbose))
        G_fatal_error("Median polish did not converge");

    /* Save residuals and optionally effects, then report the original data. */
    const int written = georesid(values.rows.data(), rows, columns, depth,
                                  east.data(), north.data(), effects, count,
                                  row_effects.data(), column_effects.data(), overall);
    if (report && print_report(original.rows.data(), values.rows.data(), output,
                                rows, columns, depth, verbose) != 0)
        G_fatal_error("Cannot write median polish report");
    return written;
}
