/****************************************************************/
/* NAME: 	put_image					*/
/*								*/
/* FUNCTION:	organize the band file row by row		*/
/*								*/
/* USAGE:	put_image(row,band)				*/
/*								*/
/* INPUT:	row -- current row number			*/
/*		band -- current band				*/
/*								*/
/* OUTPUT:	0 -- error					*/
/*		1 -- success					*/
/****************************************************************/
#include "tape.h"

int put_image(int row, int band, int ok)
{
    if (tape.n <= 0)
    {
        G_warning("Cannot read SPOT row %d band %d", row, band + 1);
        return 0;
    }
    if (!tape.wantband[band])
        return 1;
    if (ok && tape.n >= IMAGE_DATA_START + tape.lastcol)
        return put_row(tape.band[band].fd, tape.tapebuf + IMAGE_DATA_START + tape.firstcol - 1, row) >= 0;
    G_warning("Missing or short SPOT row %d band %d", row, band + 1);
    G_zero(tape.cellbuf, G_window_cols() * sizeof(CELL));
    return G_put_raster_row(tape.band[band].fd, tape.cellbuf, CELL_TYPE) >= 0;
}
