#include <cmath>

#include "local_proto.h"

/*
** find a fast approximate point on a chain to place a label
**  uses a city block distance approximation to choose the point
**  In other words use distance x+y to approximate len of hypot
*/

/*
**  return found point in *x and *y
** return 0 on success ,-1 on error
*/

int get_line_center(double *x, double *y, const line_pnts *points)
{
    int i;
    int n_points;
    const double *ux, *uy;
    double dist;		/* running total of line length */
    double half_dist;		/* half total line length */
    double len;			/* tmp length of current line seg */
    double frac;		/* overshoot / line length */

    n_points = points->n_points;
    ux = points->x;
    uy = points->y;

    if (n_points <= 0)
	return -1;
    if (n_points == 1)
    {
	*x = points->x[0];
	*y = points->y[0];
	return (0);
    }

    dist = 0.0;
    /* get total dist */
    for (i = 1 ; i < n_points ; i++)
	dist += (std::fabs(ux[i]-ux[i-1]) + std::fabs(uy[i]-uy[i-1]));
    if (dist == 0.0)
    {
	*x = points->x[0];
	*y = points->y[0];
	return (0);
    }

    half_dist = dist / 2.0;

    dist = 0.0;
    for (i = 1 ; i < n_points ; i++)
    {
	len = (std::fabs(ux[i]-ux[i-1]) + std::fabs(uy[i]-uy[i-1]));
	dist += len;
	if (dist >= half_dist)  /* we're there */
	{
	    frac = 1 - (dist - half_dist) / len;
	    *x = frac * (ux[i]-ux[i-1]) + ux[i-1];
	    *y = frac * (uy[i]-uy[i-1]) + uy[i-1];
	    return (0);
	}
    }

    fprintf (stderr, "Get_line_center failed.\n");
    *x = points->x[0];
    *y = points->y[0];
    return (-1);
}
