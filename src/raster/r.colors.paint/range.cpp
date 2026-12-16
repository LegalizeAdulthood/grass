
#include "gis.h"
#include <cstdlib>

int
quick_range (char *name, char *mapset, long *min, long *max)
{
    struct Range range;
    CELL cmin, cmax;

    if (G_read_range (name, mapset, &range) <= 0)
	return 0;
    G_get_range_min_max(&range, &cmin, &cmax);
    *min = (long) cmin; *max = (long) cmax;
    return 1;
}

int
slow_range (char *name, char *mapset, long *min, long *max)
{
    *min = *max = 0;
    fprintf(stdout, "one moment ...\n");

    int fd = G_open_cell_old(name, mapset);
    if (fd < 0)
        return 0;

    CELL *cells = G_allocate_c_raster_buf();
    int rows = G_window_rows();
    int cols = G_window_cols();
    bool first = true;
    for (int row = 0; row < rows; ++row) {
        if (G_get_c_raster_row(fd, cells, row) < 0) {
            G_free(cells);
            G_close_cell(fd);
            *min = *max = 0;
            return 0;
        }

        for (int col = 0; col < cols; ++col) {
            const CELL value = cells[col];
            if (value == 0 || G_is_c_null_value(&value))
                continue;

            if (first || value < *min)
                *min = value;
            if (first || value > *max)
                *max = value;
            first = false;
        }
    }

    G_free(cells);
    return G_close_cell(fd) >= 0;
}
