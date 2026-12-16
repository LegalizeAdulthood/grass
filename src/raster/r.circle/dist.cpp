/*
 * $Id$
 *
 * Written by Bill Brown, USA-CERL
 * January, 1993
 *
 * added min/max, -b 5/2001: Markus Neteler
 *       useful for i.(i)fft filters
 */

#include <cmath>
#include <cstdlib>
#include <limits>
#include <vector>
#include "gis.h"

int main(
    int argc,
    char *argv[])
{

    struct GModule *module;
    struct Option 	*coord, *out_file, *min, *max, *mult;
    struct Flag         *flag;
    struct Cell_head window;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Creates a raster map containing concentric "
		"rings around a given point.";

    out_file = G_define_option();
    out_file->key                    = "output";
    out_file->type                   = TYPE_STRING;
    out_file->required               = YES;
    out_file->multiple               = NO;
    out_file->description            = "Name for new raster file";

    coord = G_define_option() ;
    coord->key        = "coordinate" ;
    coord->type       = TYPE_STRING ;
    coord->required   = YES ;
    coord->key_desc   = "x,y" ;
    coord->description= "The coordinate of the center (east,north)" ;

    min = G_define_option();
    min->key                    = "min";
    min->type                   = TYPE_DOUBLE;
    min->required               = NO;
    min->description            = "minimum radius for ring/circle map (in meters)";

    max = G_define_option();
    max->key                    = "max";
    max->type                   = TYPE_DOUBLE;
    max->required               = NO;
    max->description            = "maximum radius for ring/circle map (in meters)";

    mult = G_define_option();
    mult->key                    = "mult";
    mult->type                   = TYPE_DOUBLE;
    mult->required               = NO;
    mult->description            = "Multiplier";

    flag = G_define_flag();
    flag->key         = 'b' ;
    flag->description = "Generate binary raster map" ;

    if (G_parser(argc, argv))
        return 1;

    double east, north;
    if (!coord->answers || !coord->answers[0] || !coord->answers[1] ||
        coord->answers[2] ||
        !G_scan_easting(coord->answers[0], &east, G_projection()) ||
        !G_scan_northing(coord->answers[1], &north, G_projection()))
        G_fatal_error("A valid east,north pair is required");

    const double minimum = min->answer ? atof(min->answer) : 0.0;
    const double maximum = max->answer ? atof(max->answer) :
        std::numeric_limits<double>::max();
    const double multiplier = mult->answer ? atof(mult->answer) : 1.0;
    if (!std::isfinite(minimum) || !std::isfinite(maximum) ||
        !std::isfinite(multiplier) || minimum > maximum)
        G_fatal_error("Minimum and maximum radii and multiplier must be finite and ordered");

    /* A binary pattern is useful for MASK with a specified radius. */
    const bool binary = flag->answer != 0;
    if (binary && !min->answer && !max->answer)
        G_fatal_error("Binary output requires a minimum or maximum radius");

    G_get_set_window(&window);
    G_begin_distance_calculations();
    const int fd = G_open_cell_new(out_file->answer);
    if (fd < 0)
        G_fatal_error("Unable to create raster <%s>", out_file->answer);

    std::vector<CELL> cells(window.cols);
    for (int row = 0; row < window.rows; ++row) {
        G_percent(row, window.rows, 2);
        const double center_north = G_row_to_northing(row + 0.5, &window);
        for (int col = 0; col < window.cols; ++col) {
            const double center_east = G_col_to_easting(col + 0.5, &window);
            const double distance = G_distance(east, north, center_east, center_north);
            if (distance < minimum || distance > maximum) {
                G_set_c_null_value(&cells[col], 1);
                continue;
            }
            const double value = (binary ? 1.0 : distance) * multiplier;
            if (!std::isfinite(value) || value <= std::numeric_limits<CELL>::min() ||
                value > std::numeric_limits<CELL>::max())
                G_fatal_error("Distance at row %d, column %d cannot be stored", row + 1, col + 1);
            cells[col] = static_cast<CELL>(value);
            if (cells[col] == 0)
                G_set_c_null_value(&cells[col], 1);
        }
        if (G_put_c_raster_row(fd, cells.data()) < 0)
            G_fatal_error("Unable to write circle raster row %d", row + 1);
    }
    G_percent(window.rows, window.rows, 2);
    return G_close_cell(fd) < 0 ? 1 : 0;
}
