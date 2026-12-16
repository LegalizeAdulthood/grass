/* r.out.xyz
 * Written by Bill Brown, UI GMSL.
 * Wed Jun 25 1997
 */

#include "gis.h"
#include <vector>

int main(int argc, char *argv[])
{
    struct GModule *module;
    struct Option *rast;
    struct Cell_head window;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Export GRASS raster files into xyz format.";

    rast = G_define_option();
    rast->key            	   = "input";
    rast->type           	   = TYPE_STRING;
    rast->required     	           = YES;
    rast->gisprompt    		   = "old,cell,raster";
    rast->description  		   = "Name of raster file.";

    if (G_parser (argc, argv))
	exit (-1);

    char cell_element[] = "cell";
    char any_mapset[] = "";
    char *cellmap = G_find_file2(cell_element, rast->answer, any_mapset);
    if (!cellmap)
        G_fatal_error("Couldn't find raster file %s", rast->answer);
    const RASTER_MAP_TYPE type = G_raster_map_type(rast->answer, cellmap);
    const int fd = G_open_cell_old(rast->answer, cellmap);
    if (fd < 0)
        G_fatal_error("Not able to open cellfile for [%s]", rast->answer);

    G_get_set_window(&window);
    std::vector<DCELL> cells(window.cols);
    for (int row = 0; row < window.rows; ++row) {
        G_percent(row, window.rows, 10);
        if (G_get_d_raster_row(fd, cells.data(), row) < 0)
            G_fatal_error("Unable to read raster row %d", row + 1);
        const double north = G_row_to_northing(row + 0.5, &window);
        for (int col = 0; col < window.cols; ++col) {
            const double east = G_col_to_easting(col + 0.5, &window);
            if (G_is_d_null_value(&cells[col]))
                fprintf(stdout, "%.6f %.6f NULL\n", east, north);
            else if (type == CELL_TYPE)
                fprintf(stdout, "%.6f %.6f %d\n", east, north, static_cast<CELL>(cells[col]));
            else
                fprintf(stdout, "%.6f %.6f %.6f\n", east, north, cells[col]);
        }
    }
    G_percent(window.rows, window.rows, 10);
    if (fflush(stdout) != 0)
        G_fatal_error("Unable to finish writing XYZ output");
    G_close_cell(fd);
    return 0;
}
