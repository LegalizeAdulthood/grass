/*  @ (#)rw_bdig.c	2.1  6/26/87  */
/*  -dpg  */
#include <stdio.h>
#include "Vect.h"
#include "gis.h"
#include "local_proto.h"
#include <vector>

#ifdef OLD_LIB
int write_head_bdig(FILE *digit, struct dig_head *head)
{
	return (dig_write_head_binary (digit, head));
}

int read_head_bdig(FILE *digit, struct dig_head *head)
{
	return (dig_read_head_binary (digit, head));
}

#endif /*OLD_LIB*/

/* dig_write_line ()  write a line to bdig file.  */

void dig_write_line(Map_info *Map, line_pnts *Points, double *x,
                    double *y, int n_coors, int type)
{

	/* old
    return (dig_Write_line (fp,(char) type, x, y, n_coors));
	*/

	/*newi with Vectlib*/
    if (0 > Vect_copy_xy_to_pnts (Points, x, y, n_coors))
        G_fatal_error ("Out of memory");

    if (Vect_write_line(Map, type, Points) < 0)
        G_fatal_error("Could not write DLG geometry");

}

/* dig_write_point ()  create a digit Point line from a single x, y and write
*  it to bdig file.  */

void dig_write_point(Map_info *Map, line_pnts *Points, double *x,
                     double *y, int type)
{

    int  n_coors ;
    double xa[2];
    double ya[2];

    n_coors = 2 ;
    xa[0] = xa[1] = *x;
    ya[0] = ya[1] = *y;
    /*old
    return (dig_Write_line (fp, (char) type, xa, ya, n_coors));
    */

	/*newi with Vectlib*/
    if (0 > Vect_copy_xy_to_pnts (Points, xa, ya, n_coors))
        G_fatal_error ("Out of memory");

    if (Vect_write_line(Map, type, Points) < 0)
        G_fatal_error("Could not write DLG geometry");
}

/* breakout_xy() takes an array of x,y coordinates and
*  these are used to avoid allocation of memory everytime  */
static std::vector<double> xarray;
static std::vector<double> yarray;

int breakout_xy(double *coors, int n_coors, double **x, double **y)
{
    int fromcnt, tocnt;
    xarray.resize(n_coors);
    yarray.resize(n_coors);

    /* load x and y from coors array */
    fromcnt = tocnt = 0;
    for (fromcnt = 0 ; fromcnt < 2*n_coors ; )
    {
	xarray[tocnt] = coors[fromcnt++];
	yarray[tocnt] = coors[fromcnt++];
	tocnt++;
    }

    /*  repoint the arg pointers  */
    *x = xarray.data();
    *y = yarray.data();

    return (0);
}

