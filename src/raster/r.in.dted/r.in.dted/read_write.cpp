#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include "gis.h"
#include "dtedgis.h"

/*
 *  This could be faster by using seeks to avoid reading the
 *  entire column record to fill the cached block, but then
 *  we wouldn't be able to make use of the checksum, so I
 *  wrote it the slow, precise way.  The DTED may be read
 *  several times, depending on the value of BLOCK_ROWS and
 *  the number of rows in the file.  The latest version of
 *  GRASS didn't support random writing, although earlier
 *  versions did - so we avoid it here.
*/

int do_read_write (FILE *dtedfp, int grassfd,
    int nrows, int ncols, int quiet, char *ebuf, int pole_flag)
{
    int row, col, i, j;
    int brow, erow, cacherows;
    int pole_skip = -1;

    /* see get_header for explanation */
    switch(pole_flag){
	case NORTH_POLE:
	    pole_skip = 0;        /* GRASS row to leave out */
	    nrows++;
	    break;
	case SOUTH_POLE:
	    pole_skip = nrows;  /* GRASS row to leave out */
	    nrows++;
	    break;
	default:
	    break;
    }

    /* Allocate one GRASS row, a cached ribbon, and one DTED column. */
    std::vector<CELL> cell(ncols);
    std::vector<dted_d> write_block(static_cast<size_t>(BLOCK_ROWS) * ncols);
    std::vector<dted_d> dbuf(nrows);

    if (!quiet) fprintf(stderr, "Percent Complete: ");

    for (row = 0; row < nrows; row++)
    {
	    if(!quiet) G_percent(row, nrows, 5);

	    if(!(row%BLOCK_ROWS)){
		if(row) {
		    erow = brow-1;
		    brow = (erow < BLOCK_ROWS? 0: brow-BLOCK_ROWS);
		}
		else {
		    erow = nrows-1;
		    brow = (nrows <= BLOCK_ROWS? 0: nrows-BLOCK_ROWS);
		}
		cacherows = erow - brow +1;
		if (fseek(dtedfp, FIRST_REC, SEEK_SET) != 0) {
		    sprintf(ebuf, "Cannot seek to the first DTED record");
		    return -1;
		}
		for (col = 0; col < ncols; col++){
		    if(col != read_record(dtedfp, nrows, dbuf.data())){
			sprintf(ebuf,"Read error column %d\n", col);
			return (-1);
		    }
		    i = (col*BLOCK_ROWS)+(BLOCK_ROWS-cacherows);
		    for(j=brow; j<=erow;  j++, i++){
			write_block[i] = dbuf[j];
		    }
		}
	    }

	    if(pole_flag && pole_skip == row) continue;
	    /* copy values from data block to current row, converting
	       dted nulls to GRASS nulls */
	    for (col = 0; col < ncols; col++){
		const dted_d val = write_block[(col*BLOCK_ROWS)+
				(BLOCK_ROWS-1-(row%BLOCK_ROWS))];
		if(val == DTED_NULL)
		    G_set_c_null_value(&cell[col], 1);
		else
		    cell[col] = val;
	    }

	    if (G_put_raster_row(grassfd, cell.data(), CELL_TYPE) < 0 ){
		sprintf(ebuf, "Can't write new raster row!!");
		return(-1);
	    }
    }
    if(!quiet) G_percent(row,nrows, 5);

    return(1);
}
