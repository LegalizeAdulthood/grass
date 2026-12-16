/*****************/
/** randsurf()	**/
/*****************/

#include <math.h>
#include "gis.h"
#include "gmath.h"
#include "local_proto.h"
#include <limits>
#include <random>

int randsurf (
    char *out,				/* Name of cell files to be opened.	*/
    int min,
    int max,			/* Minimum and maximum cell values.	*/
    bool integer
)

{

	int	nrows,ncols;		/* Number of cell rows and columns	*/



	void	*row_out;		/* Buffer just large enough to hold one	*/
                                        /* row of the raster map layer.		*/

	int	fd_out;			/* File descriptor - used to identify 	*/
					/* open cell files.			*/


	int	row_count,col_count;


	/****** INITIALISE RANDOM NUMBER GENERATOR ******/

	std::random_device source;
	std::mt19937 engine(source());
	std::uniform_int_distribution<CELL> pick(min, max);
	const RASTER_MAP_TYPE type = integer ? CELL_TYPE : DCELL_TYPE;
	rand1(-1 - static_cast<int>(source() % std::numeric_limits<int>::max()));

	/****** OPEN CELL FILES AND GET CELL DETAILS ******/

        if ( (fd_out=G_open_raster_new(out, type)) <0)
        {
                char err[256];
                sprintf(err,"ERROR: Problem opening output file.");
                G_fatal_error("%s", err);
        }

	nrows = G_window_rows();
	ncols = G_window_cols();

	row_out = G_allocate_raster_buf(type);


	/****** PASS THROUGH EACH CELL ASSIGNING RANDOM VALUE ******/

	for (row_count=0;row_count<nrows;row_count++)
	{
	    for (col_count=0;col_count<ncols;col_count++)
		{
                    if (integer)
                        static_cast<CELL *>(row_out)[col_count] = pick(engine);
                    else
                        static_cast<DCELL *>(row_out)[col_count] =
                            rand1(2742) * (static_cast<double>(max) - min) + min;
                }

	    /* Write contents row by row */
	    if (G_put_raster_row(fd_out, row_out, type) < 0)
	        G_fatal_error("Unable to write random raster row");
	}


	/****** CLOSE THE CELL FILE ******/

	G_free(row_out);
	if (G_close_cell(fd_out) < 0)
	    G_fatal_error("Unable to close random raster");

	return 0;
}
