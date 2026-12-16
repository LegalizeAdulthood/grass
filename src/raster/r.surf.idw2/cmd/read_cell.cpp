#include <cstdlib>
#include <cmath>
#include "gis.h"
#include "local_proto.h"

int read_cell (char *name)
{
    int fd;
    CELL *cell;
    struct Cell_head window, cellhd;
    int row, col;
    double z,north;
    char *mapset;

    char any_mapset[] = "";
    mapset = G_find_cell(name, any_mapset);
    if (mapset == NULL)
    {
	fprintf (stderr, "%s: %s - map not found\n", G_program_name(), name);
	exit(1);
    }

    G_get_window (&window);

/* Set window to align with input cell file */
    G_get_cellhd (name, mapset, &cellhd);
    G_align_window (&window, &cellhd);
    G_set_window (&window);

    cell = G_allocate_cell_buf();

    fd = G_open_cell_old (name, mapset);
    if (fd < 0)
    {
	fprintf (stderr, "%s: can't open %s\n", G_program_name(), name);
	exit(1);
    }

    fprintf (stderr, "Reading raster map <%s> ...", name);

    for (row = 0; row < window.rows; row++)
    {
	G_percent (row, window.rows, 1);
	north = G_row_to_northing(row + .5, &window);
	if (G_get_map_row_nomask (fd, cell, row) < 0)
	    exit(1);
	for (col = 0; col < window.cols; col++) {
	    z = cell[col];
	    if (z != 0)
		newpoint(z, G_col_to_easting(col + .5, &window), north);
	}
    }
    G_percent (row, window.rows, 1);

    G_close_cell (fd);
    G_free(cell);

/* reset the window */
    G_get_window (&window);
    G_set_window (&window);

    return 0;
}
