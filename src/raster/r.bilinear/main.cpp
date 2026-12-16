/* Written by Bill Brown, USA-CERL
   Thu Jul 27, 1995
 */

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <utility>
#include <vector>
#include "gis.h"

int main(int argc, char *argv[])
{
    struct GModule *module;
    struct Option *rastin, *rastout;
    struct Option *eastoff, *northoff;
    struct Cell_head region, source_region;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Bilinear interpolation utility for raster map layers.";

    rastin = G_define_option();
    rastin->key            	   = "input";
    rastin->type           	   = TYPE_STRING;
    rastin->required     	           = YES;
    rastin->gisprompt    		   = "old,cell,raster";
    rastin->description  		   = "Name of existing raster file.";

    rastout = G_define_option();
    rastout->key                    = "output";
    rastout->type                   = TYPE_STRING;
    rastout->required               = YES;
    rastout->gisprompt              = "new,cell,raster";
    rastout->description            = "Name of new raster file.";

    northoff = G_define_option();
    northoff->key                    = "north";
    northoff->type                   = TYPE_DOUBLE;
    northoff->description            = "specific input value to be assigned to the north and/or south poles for longitude-latitude grids";
    northoff->required               = NO;

    eastoff = G_define_option();
    eastoff->key                    = "east";
    eastoff->type                   = TYPE_DOUBLE;
    eastoff->description            = "specific input value to be assigned to the north and/or south poles for longitude-latitude grids";
    eastoff->required               = NO;

    if (G_parser(argc, argv))
        return 1;

    const double east_offset = eastoff->answer ? atof(eastoff->answer) : 0.0;
    const double north_offset = northoff->answer ? atof(northoff->answer) : 0.0;
    if (!std::isfinite(east_offset) || !std::isfinite(north_offset))
        G_fatal_error("Offsets must be finite");

    G_get_set_window(&region);
    char any_mapset[] = "";
    char *mapset = G_find_cell2(rastin->answer, any_mapset);
    if (!mapset)
        G_fatal_error("Couldn't find raster file %s", rastin->answer);

    /* Set the window to the old map and allocate two input rows. */
    if (G_get_cellhd(rastin->answer, mapset, &source_region) < 0 ||
        G_set_window(&source_region) < 0)
        G_fatal_error("Unable to set input raster window");
    std::vector<CELL> upper(source_region.cols), lower(source_region.cols);

    /* Open the old map. */
    const int input = G_open_cell_old(rastin->answer, mapset);
    if (input < 0)
        G_fatal_error("Unable to open input raster <%s>", rastin->answer);

    /* Reset the window to the current region and open the new map. */
    if (G_set_window(&region) < 0)
        G_fatal_error("Unable to restore output raster window");
    const int output = G_open_raster_new(rastout->answer, FCELL_TYPE);
    if (output < 0)
        G_fatal_error("Unable to open output raster <%s>", rastout->answer);
    G_suppress_warnings(1);  /* otherwise get complaints about window changes */
    std::vector<FCELL> cells(region.cols);

    int stored_upper = -1, stored_lower = -1;
    for (int row = 0; row < region.rows; ++row) {
        G_percent(row, region.rows, 2);
        const double north = G_row_to_northing(row + 0.5, &region) + north_offset;
        /* Leave cells outside the source extent as NULL. */
        if (north > source_region.north || north <= source_region.south) {
            G_set_f_null_value(cells.data(), region.cols);
            if (G_put_f_raster_row(output, cells.data()) < 0)
                G_fatal_error("Unable to write output raster row %d", row + 1);
            continue;
        }

        /* Clamp at the edge cell centers. */
        const double source_y = std::clamp(G_northing_to_row(north, &source_region) - 0.5,
                                          0.0, static_cast<double>(source_region.rows - 1));
        const int top = std::min(static_cast<int>(source_y), std::max(0, source_region.rows - 2));
        const int bottom = std::min(top + 1, source_region.rows - 1);
        const double u = source_y - top;

        if (stored_upper != top || stored_lower != bottom) {
            if (G_set_window(&source_region) < 0)
                G_fatal_error("Unable to switch to input raster window");

            /* The previous lower row may be the next upper row. */
            if (top == stored_lower) {
                upper.swap(lower);
                std::swap(stored_upper, stored_lower);
            }
            if (stored_upper != top &&
                G_get_c_raster_row(input, upper.data(), top) < 0)
                G_fatal_error("Unable to read input row %d", top + 1);
            if (stored_lower != bottom &&
                G_get_c_raster_row(input, lower.data(), bottom) < 0)
                G_fatal_error("Unable to read input row %d", bottom + 1);
            stored_upper = top;
            stored_lower = bottom;
            if (G_set_window(&region) < 0)
                G_fatal_error("Unable to switch to output raster window");
        }

        for (int col = 0; col < region.cols; ++col) {
            const double east = G_col_to_easting(col + 0.5, &region) + east_offset;
            if (east < source_region.west || east >= source_region.east) {
                G_set_f_null_value(&cells[col], 1);
                continue;
            }
            const double source_x = std::clamp(G_easting_to_col(east, &source_region) - 0.5,
                                              0.0, static_cast<double>(source_region.cols - 1));
            const int left = std::min(static_cast<int>(source_x), std::max(0, source_region.cols - 2));
            const int right = std::min(left + 1, source_region.cols - 1);
            const double t = source_x - left;
            const CELL c1 = upper[left], c2 = upper[right],
                       c3 = lower[left], c4 = lower[right];
            if (G_is_c_null_value(&c1) || G_is_c_null_value(&c2) ||
                G_is_c_null_value(&c3) || G_is_c_null_value(&c4))
                G_set_f_null_value(&cells[col], 1);
            else {
                const double value = (1.0 - t) * (1.0 - u) * c1 +
                    t * (1.0 - u) * c2 + t * u * c4 + u * (1.0 - t) * c3;
                cells[col] = static_cast<FCELL>(value + 0.5);
            }
        }
        if (G_put_f_raster_row(output, cells.data()) < 0)
            G_fatal_error("Unable to write output raster row %d", row + 1);
    }
    G_percent(region.rows, region.rows, 2);
    G_close_cell(input);
    return G_close_cell(output) < 0 ? 1 : 0;
}
