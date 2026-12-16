#include "gis/gis_fd.h"
#include "filter.h"
#include "rowio.h"
#include "glob.h"

int
execute_filter (ROWIO *r, int out, FILTER *filter, CELL *cell)
{
    int i;
    int count;
    int size;
    int row, rcount;
    int col, ccount;
    int startx, starty;
    int dx, dy;
    int mid;
    CELL **bufs, **box, *cp;

    size = filter->size;
    mid = size/2;
    bufs = (CELL **) G_malloc (size * sizeof(CELL *));
    box  = (CELL **) G_malloc (size * sizeof(CELL *));

    switch (filter->start)
    {
    case UR:
	startx = ncols - size;
	starty = 0;
	dx = -1;
	dy = 1;
	break;
    case LL:
	startx = 0;
	starty = nrows - size;
	dx = 1;
	dy = -1;
	break;
    case LR:
	startx = ncols - size;
	starty = nrows - size;
	dx = -1;
	dy = -1;
	break;
    case UL:
    default:
	startx = 0;
	starty = 0;
	dx = 1;
	dy = 1;
	break;
    }
    direction = dy;
#ifdef DEBUG
fprintf (stdout,"direction %d, dx=%d, dy=%d\n", direction,dx,dy);
#endif

    rcount = nrows - (size - 1);
    ccount = ncols - (size - 1);

/* rewind output */
    if (gis_fd_seek(out, 0, SEEK_SET) < 0)
        G_fatal_error("Error rewinding temporary file");

/* copy border rows to output */
    row = starty;
    for (i=0; i < mid; i++)
    {
	cp = (CELL *) rowio_get (r, row);
	if (gis_fd_write(out, cp, buflen) != buflen)
	    G_fatal_error("Error writing temporary file");
	row += dy;
    }

/* for each row */
    for (count=0; count < rcount; count++)
    {
if (!silent) G_percent (count, rcount, 2);
	row = starty;
	starty += dy;
	/* get "size" rows */
	for (i=0; i < size; i++)
	{
	    bufs[i] = (CELL *) rowio_get (r, row);
	    box[i] = bufs[i] + startx;
	    row += dy;
	}
	if (filter->type == SEQUENTIAL)
	    cell = bufs[mid];
    /* copy border */
	cp = cell;
	for (i=0; i < mid; i++)
	    *cp++ = bufs[mid][i];

	/* filter row */
	col = ccount;
	while (col--)
	{
	    if(zero_only)
	    {
		if(!box[mid][mid])
		    *cp++ = apply_filter (filter, box);
		else
		    *cp++ = box[mid][mid];
	    }
	    else
	    {
		*cp++ = apply_filter (filter, box);
	    }
	    for (i=0; i < size; i++)
		box[i] += dx;
	}

    /* copy border */
	for (i=ncols-mid; i < ncols; i++)
	    *cp++ = bufs[mid][i];

	/* write row */
	if (gis_fd_write(out, cell, buflen) != buflen)
	    G_fatal_error("Error writing temporary file");
    }
if (!silent) G_percent (count, rcount, 2);

/* copy border rows to output */
    row = starty + mid*dy;
    for (i=0; i < mid; i++)
    {
	cp = (CELL *) rowio_get (r, row);
	if (gis_fd_write(out, cp, buflen) != buflen)
	    G_fatal_error("Error writing temporary file");
	row += dy;
    }

    G_free(box);
    G_free(bufs);
    return 0;
}
