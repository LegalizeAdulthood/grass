#include "gis.h"
#include "local_proto.h"
#include <cstdlib>

int
get_range (char *name, char *mapset, long *min, long *max, int quiet)
{
	struct Range range;
	int nrows, ncols, row, col;
	CELL *cell;
	int fd;
	CELL cmin, cmax;
	struct Cell_head cellhd;

	if (G_read_range (name, mapset, &range) < 0)
	{
		G_init_range (&range); /* read the file to get the range */
		if (G_get_cellhd(name, mapset, &cellhd) < 0 || G_set_window(&cellhd) < 0)
            G_fatal_error("Unable to read region for <%s>", name);
		cell = G_allocate_cell_buf();
		fd = G_open_cell_old (name, mapset);
		if (fd < 0)
			exit(1);
		nrows = G_window_rows();
		ncols = G_window_cols();
		if (!quiet)
			fprintf (stderr, "Reading %s ...", name);
		for (row = 0; row < nrows; row++)
		{
			if (!quiet)
				G_percent (row, nrows, 2);
			if (G_get_c_raster_row_nomask(fd, cell, row) < 0)
				exit(1);
			for (col = 0; col < ncols; col++)
				G_update_range (cell[col], &range);
		}
		if (!quiet)
			G_percent (row, nrows, 2);
		G_close_cell(fd);
		G_free (cell);
	}

	G_get_range_min_max (&range, &cmin, &cmax);
	if (G_is_c_null_value(&cmin) || G_is_c_null_value(&cmax))
        G_fatal_error("Raster <%s> has no category range", name);
	*min = cmin;
	*max = cmax;

	return 0;
}
