/* The legacy build offered shell sort by pete <pfiland@mindspring.com>,
 * C qsort, and qisort. Use the standard typed sort for cell order.
 */
#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <vector>

#include "gis.h"
#include "site.h"
#include "cell_site.h"

Site_Counts CS_Make_Index(FILE *input, int attribute, Cell_head *window, Cell_Site **output)
{
    *output = nullptr;
    Site_Counts result{0, 0};

    int dimensions = 0, strings = 0, numbers = 0;
    RASTER_MAP_TYPE category = -1;
    if (G_site_describe(input, &dimensions, &category, &strings, &numbers) != 0)
        return {-1, result.discard};
    if (attribute < 0 || attribute >= numbers)
    {
        G_warning("Decimal site attribute %d does not exist", attribute + 1);
        return {-1, result.discard};
    }

    const std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
        G_site_new_struct(category, dimensions, strings, numbers), G_site_free_struct);
    if (!site)
        return {-1, result.discard};

    std::vector<Cell_Site> sites;
    int status = 0;
    while ((status = G_site_get(input, site.get())) == 0)
    {
        if (!G_site_in_region(site.get(), window))
        {
            if (result.discard == std::numeric_limits<int>::max())
                return {-1, result.discard};
            ++result.discard;
            continue;
        }
        const int row = static_cast<int>(G_northing_to_row(site->north, window));
        const int col = static_cast<int>(G_easting_to_col(site->east, window));
        const double datum = site->dbl_att[attribute];
        if (!std::isfinite(datum) || row < 0 || row >= window->rows ||
            col < 0 || col >= window->cols ||
            sites.size() == static_cast<std::size_t>(std::numeric_limits<int>::max()))
            return {-1, result.discard};
        sites.push_back({row, col, datum});
    }
    if (status != EOF || ferror(input))
        return {-1, result.discard};

    if (!sites.empty())
    {
        std::sort(sites.begin(), sites.end(), [](const Cell_Site &left, const Cell_Site &right)
        {
            if (left.row != right.row)
                return left.row < right.row;
            if (left.col != right.col)
                return left.col < right.col;
            return left.datum < right.datum;
        });
        *output = static_cast<Cell_Site *>(G_malloc(sites.size() * sizeof(Cell_Site)));
        std::copy(sites.begin(), sites.end(), *output);
        result.count = static_cast<int>(sites.size());
#ifdef DEBUG
        CS_dump(*output, result.count);
#endif
    }
    return result;
}

#  ifdef DEBUG
#include <float.h>
/* dump the contents of the array to stdout */
void CS_dump (const Cell_Site *cs_array, int count)
{
    int i;

    if (cs_array == NULL || count <= 0) return;
    printf ("DEBUG: CS_dump (%p, %d)\n", (void *)cs_array, count);
    for (i = 0; i < count; i++)
        printf ("[%3d](%3d, %3d) = %1.*E\n", i, cs_array[i].row,
                cs_array[i].col, DBL_DIG, cs_array[i].datum);
    printf ("END\n");
}
#  endif
