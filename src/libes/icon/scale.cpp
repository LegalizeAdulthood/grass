#include "gis.h"
#include "icon.h"

int scale_icon (ICON *old,ICON *scaled, float scale)
{
    int row, col;
    int r,c;

    if (scale <= 0.0) scale = 1.0;
    else if (scale < .5) scale = .5;

    scaled->nrows = old->nrows * scale;
    scaled->ncols = old->ncols * scale;

    if (scaled->nrows <= 0 || scaled->ncols <= 0)
    {
	scaled->ncols = 1;
	scaled->nrows = 1;
    }

    scaled->map = (char **) G_malloc (scaled->nrows * sizeof (char *));
    for (row = 0; row < scaled->nrows; row++)
	G_zero (scaled->map[row] = static_cast<char *>(G_malloc(scaled->ncols)), scaled->ncols);

    for (row = 0; row < scaled->nrows; row++)
    {
	r = row/scale;
	if (r >= old->nrows) break;

	for (col = 0; col < scaled->ncols; col++)
	{
	    c = col/scale;
	    if (c >= old->ncols) break;

	    scaled->map[row][col] = old->map[r][c];
	}
    }

    scaled->xref = old->xref * scale;
    scaled->yref = old->yref * scale;

    return 0;
}
