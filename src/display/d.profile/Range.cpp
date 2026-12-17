#include <algorithm>
#include <memory>
#include "gis.h"
#include <stdlib.h>
#include <stdio.h>

int WindowRange(char *name, char *mapset, long *minimum, long *maximum)
{
    const int raster = G_open_cell_old(name, mapset);
    if (raster < 0)
        return 1;

    const int rows = G_window_rows();
    const int columns = G_window_cols();
    const std::unique_ptr<CELL, decltype(&G_free)> cells(G_allocate_cell_buf(), G_free);
    bool have_value = false;
    *minimum = *maximum = 0;
    for (int row = 0; row < rows; ++row)
    {
        if (G_get_c_raster_row(raster, cells.get(), row) < 0)
        {
            G_close_cell(raster);
            return 1;
        }
        for (int column = 0; column < columns; ++column)
        {
            const CELL &cell = cells.get()[column];
            if (G_is_c_null_value(&cell))
                continue;
            const long value = cell;
            if (!have_value)
            {
                *minimum = *maximum = value;
                have_value = true;
            }
            else
            {
                *minimum = std::min(*minimum, value);
                *maximum = std::max(*maximum, value);
            }
        }
    }
    G_close_cell(raster);
    return 0;
}

int quick_range (char *name, char *mapset, long *min, long *max)
{
    struct Range range;
    struct FPRange fprange;
    CELL xmin,xmax;
    DCELL fpxmin, fpxmax;
    RASTER_MAP_TYPE a;

    switch(G_raster_map_type(name,mapset))
    {
	    case CELL_TYPE:
                if (G_read_range (name, mapset, &range) <= 0)
			return 0;
                G_get_range_min_max (&range, &xmin, &xmax);
                *max = xmax;
                *min = xmin;
		break;
	    default:
                if (G_read_fp_range (name, mapset, &fprange) <= 0)
			return 0;
                G_get_fp_range_min_max (&fprange, &fpxmin, &fpxmax);
                *max = (long) fpxmax;
                *min = (long) fpxmin;
		break;
    }
    return 1;
}

int
slow_range (char *name, char *mapset, long *min, long *max)
{
    FILE *fd;
    int first;
    long n;
    int ok;
    char buf[512];

    *min = *max = 0;

    fprintf (stdout,"one moment ...\n");
    sprintf (buf, "Gdescribe -r -1 '%s in %s'",name,mapset);
    fd = popen (buf,"r");
    if (fd == NULL)
	return 0;
    ok = 1;
    first = 1;
    while (ok && fgets(buf,sizeof(buf),fd))
    {
	ok = (sscanf (buf, "%ld", &n)==1);
	if (!ok) break;
	if (n==0) continue;
	*max = n;
	if (first) *min = n;
	first = 0;
    }
    pclose (fd);
    if (!ok)
	*min = *max = 0;
    return ok;
}
