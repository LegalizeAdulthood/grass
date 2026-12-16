/* Find 'centroids' of all cats.  Most useful with cats which are
   like clumps (contiguous areas), but will work on any file.
   Respects the current window and mask.
   Category zero and negative categories are not done!
   Returned centroids are (row, col) pairs in n, e.
   Returned value is 0 for most cases, > 0 if 'both' method
     selected and some values fell outside 'clumps', and were
     adjusted.
   Two methods can be used: 'distance-weighted' and 'counting'.

   Method 0 = 'counting' or 'clump'; centroid point guaranteed
                         to be at a cell of the given category.
          1 = Both 0 and 2 are run; if method 2 centroid is on
                         cell of proper cat, it is used, otherwise
                         method 1 value is substituted.
          2 = 'distance-weighted'; row = sigma(row)/n,
                                   col = sigma(col)/n.
*/
#include "gis.h"
#include <cstdint>
#include <vector>

int centroids(
int fd,     /* File descriptor of map layer to process */
            /* This file is assumed to be opened before calling */
            /*   centroids. */
int *e,int *n, /* Pointers to arrays at least max+1 long */
int method, /* 0, 1, or 2; see above. */
int max)    /* Highest positive cat number in map layer */
{
CELL *cell_buf, v;
int i, adjusted, left, right;
int64_t numb;
std::vector<int64_t> count(static_cast<size_t>(max) + 1);
std::vector<int64_t> east_sum(static_cast<size_t>(max) + 1), north_sum(static_cast<size_t>(max) + 1);
int row, col, rows, cols;
adjusted = 0;

cell_buf = G_allocate_cell_buf();
		/* space to accumulate counts */


/* zero the count totals */
for ( i=0; i<=max; i++)
	{ count[i] = 0; e[i] = 0; n[i] = 0; }

/* do rows and columns through window and mask */
/*  to do counting */
rows =  G_window_rows();
cols =  G_window_cols();
for (row = 0; row < rows; row ++)
	{
	if (G_get_map_row(fd, cell_buf, row) < 0)  /* get a row */
            G_fatal_error("Unable to read clump raster row %d", row + 1);
	for (col=0; col < cols; col++)
		{
		v = cell_buf[col];  /* next cell value in row */
		if (v < 1) continue; /* can't handle 0 or - values */
		if (v > max)
                    G_fatal_error("Clump category exceeds its raster range");
		count[v]++;
		if (method > 0)  /* acccumulate row, col weights */
			{
			east_sum[v] += col;
			north_sum[v] += row;
			}
		}
	}

/* compute averages */
if (method > 0)
	for (i=0; i <= max; i++)
	{
	if (numb=count[i])
			{
			e[i] = static_cast<int>(east_sum[i] / numb);
			n[i] = static_cast<int>(north_sum[i] / numb);
			}
	}

/* substitute 'count' centroids for 'weighted' ones, if necessary */
if (method == 1)
	{
	for (i=1; i <= max; i++)
		{
		if (count[i])
			{
			row = n[i]; col = e[i];
			/* get cell at row,col */
			if (G_get_map_row(fd, cell_buf, row) < 0)
                G_fatal_error("Unable to read clump raster row %d", row + 1);
			v = cell_buf[col];
			if (v > 0)
				if (v==i) count[i] = 0; /* weighted is acceptable */
					else adjusted++;
			}
		}
	}

/* compute middle cell; zeros will remain zeros */
for (i=1; i <= max; i++)
	count[i] = (count[i] +1) / 2;

/* go through map again */
for (row=0; row < rows; row++)
	{
	if (G_get_map_row(fd, cell_buf, row) < 0)
                G_fatal_error("Unable to read clump raster row %d", row + 1);
	for (col=0; col < cols; col++)
		{
		v = cell_buf[col];
		if (v < 1 ) continue;
		if (count[v]==0) continue;
		if ((--count[v]) == 0) /* then this is middle cell */
			{
			n[v] = row;
			/* find row-center in this clump */
			left = right = col;
			/* left edge first */
			while (left > 0)
				if ( cell_buf[--left] != v ) { left++; break;}
			/* then right edge */
			while (right + 1 < cols)
				if ( cell_buf[++right] !=v ) {right--; break;}
			e[v] = left + (right - left) / 2;
			}
		}
	}
G_free(cell_buf);
return (adjusted);
}/* end of centroids() */

