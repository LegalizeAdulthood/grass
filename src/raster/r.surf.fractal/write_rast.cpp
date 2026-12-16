/* updated to GRASS 5FP 11/99 Markus Neteler */
/***************************************************************************/
/***                                                                     ***/
/***                            write_rast()                             ***/
/***  Extracts real component from complex array and writes as raster.   ***/
/***                  Jo Wood, V1.0, 20th October, 1994  		 ***/
/***                                                                     ***/
/***************************************************************************/

#include "frac.h"
#include <string>

int
write_rast (
    double *data[2],		/* Array holding complex data.		*/
    int nn,			/* Size of side of array.		*/
    int step		/* Version of file to send.		*/
)
{

    /*------------------------------------------------------------------*/
    /*                              INITIALISE                         	*/
    /*------------------------------------------------------------------*/

    DCELL       *row_out;   	/* Buffers to hold raster rows.		*/

    std::string file_name;	/* Name of each file to be written	*/

    int         nrows,          /* Will store the current number of     */
                ncols,          /* rows and columns in the raster.      */

                row,col;        /* Counts through each row and column   */
                                /* of the input raster.                 */

    nrows = G_window_rows();    /* Find out the number of rows and 	*/
    ncols = G_window_cols();    /* columns of the raster view.     	*/

    row_out = G_allocate_d_raster_buf();

    /*------------------------------------------------------------------*/
    /*         Open new file and set the output file descriptor.        */
    /*------------------------------------------------------------------*/

    if (Steps != step)
	file_name = std::string(rast_out_name) + "." + std::to_string(step);
    else
	file_name = rast_out_name;

    if ( (fd_out=G_open_raster_new(file_name.data(), DCELL_TYPE)) <0)
    {
        char err[256];
        sprintf(err,"ERROR: Problem opening output file.");
        G_fatal_error("%s", err);
    }

    /*------------------------------------------------------------------*/
    /*  Extract real component of transform and save as a GRASS raster. */
    /*------------------------------------------------------------------*/

    for(row=0; row<nrows; row++)
    {
        for(col = 0; col < ncols; col++)
            *(row_out + col) = (DCELL) (*(data[0] + row*nn + col) * 100000);

        if (G_put_d_raster_row(fd_out, row_out) < 0)
            G_fatal_error("Unable to write fractal raster row");
    }

    G_free(row_out);
    if (G_close_cell(fd_out) < 0)
        G_fatal_error("Unable to close fractal raster");
    return 0;
}
