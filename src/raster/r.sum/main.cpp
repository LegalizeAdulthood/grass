/* Written by Bill Brown, UIUC GIS Laboratory
 */

#include <cstdio>
#include <vector>
#include "gis.h"

int main(int argc, char *argv[])
{
    struct GModule *module;
    struct Option *rast;
    struct Cell_head window;

    G_gisinit (argv[0]);

	module = G_define_module();
    module->description =
		"Sums up the raster cell values.";

    rast = G_define_option();
    rast->key            	   = "rast";
    rast->type           	   = TYPE_STRING;
    rast->required     	           = YES;
    rast->gisprompt    		   = "old,cell,raster";
    rast->description  		   = "Name of incidence or density file.";


    if (G_parser (argc, argv))
	return 1;

    char any_mapset[] = "";
    char *mapset = G_find_cell2(rast->answer, any_mapset);
    if (!mapset)
        G_fatal_error("Couldn't find raster file %s", rast->answer);
    const int fd = G_open_cell_old(rast->answer, mapset);
    if (fd < 0)
        G_fatal_error("Unable to open raster <%s>", rast->answer);

    G_get_set_window(&window);
    std::vector<DCELL> cells(window.cols);
    double sum = 0.0;
    fprintf(stderr, "Reading %s...", rast->answer);
    for (int row = 0; row < window.rows; ++row) {
        G_percent(row, window.rows, 10);
        if (G_get_d_raster_row(fd, cells.data(), row) < 0)
            G_fatal_error("Unable to read raster row %d", row + 1);
        for (DCELL cell : cells)
            if (!G_is_d_null_value(&cell))
                sum += cell;
    }
    G_percent(window.rows, window.rows, 10);
    G_close_cell(fd);
    fprintf(stdout, "SUM = %f\n", sum);
    return fflush(stdout) == 0 ? 0 : 1;
}
