#include <math.h>

#include "imagery.h"

int I_cluster_assign ( struct Cluster *C, int *interrupted)
{
    int p, c;
    int class_index, band;
    double d,q;
    double dmin;

/*
fprintf (stderr,"I_cluster_assign(npoints=%d,nclasses=%d,nbands=%d)\n",
    C->npoints, C->nclasses, C->nbands);
*/

    for (p = 0; p < C->npoints; p++)
    {
	if (*interrupted) return -1;

	dmin = HUGE_VAL;
	class_index = 0;
	for (c = 0; c < C->nclasses; c++)
	{
	    d = 0.0;
	    for (band = 0; band < C->nbands; band++)
	    {
		q = (double) C->points[band][p];
		q -= C->mean[band][c];
		d += q*q;
	    }
	    if (c == 0 || d < dmin)
	    {
		class_index = c;
		dmin = d;
	    }
	}
	C->class_index[p] = class_index;
	C->count[class_index]++;
	for (band = 0; band < C->nbands; band++)
	    C->sum[band][class_index] += (double) C->points[band][p] ;
    }

	return 0;
}
