/* updated to FP support 11/99 Markus Neteler */
/*****************/
/** gaussurf()	**/
/*****************/

#include <math.h>
#include "gis.h"
#include "gmath.h"
#include "local_proto.h"
#include <limits>
#include <random>

int gaussurf (
    char *out,				/* Name of cell files to be opened.	*/
    double mean,
    double sigma			/* Distribution parameters.		*/
)

{

	int	nrows,ncols;		/* Number of cell rows and columns	*/



	DCELL	*row_out;		/* Buffer just large enough to hold one	*/
                                        /* row of the raster map layer.		*/

	int	fd_out;			/* File descriptor - used to identify 	*/
					/* open cell files.			*/


	int	row_count,col_count;


	/****** INITIALISE RANDOM NUMBER GENERATOR ******/

	std::random_device source;
	rand1(-1 - static_cast<int>(source() % std::numeric_limits<int>::max()));

	/****** OPEN CELL FILES AND GET CELL DETAILS ******/

	fd_out = G_open_raster_new(out, DCELL_TYPE);
	if (fd_out < 0)
	    G_fatal_error("Unable to open output raster <%s>", out);

	nrows = G_window_rows();
	ncols = G_window_cols();

	row_out = G_allocate_d_raster_buf();


	/****** PASS THROUGH EACH CELL ASSIGNING RANDOM VALUE ******/

	for (row_count=0;row_count<nrows;row_count++)
	{
	    for (col_count=0;col_count<ncols;col_count++)
		*(row_out+col_count) = sigma == 0 ? mean : gauss(2742) * sigma + mean;

	    /* Write contents row by row */
	    if (G_put_d_raster_row(fd_out, row_out) < 0)
	        G_fatal_error("Unable to write Gaussian raster row");
	}


	/****** CLOSE THE CELL FILE ******/

	G_free(row_out);
	if (G_close_cell(fd_out) < 0)
	    G_fatal_error("Unable to close Gaussian raster");

	return 0;
}
